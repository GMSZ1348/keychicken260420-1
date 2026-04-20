#include "event_bus.h"
#include "os_queue.h"
#include "os_thread.h"
#include <stddef.h>

// ���ò���
#define MAX_SUBSCRIBERS_PER_EVENT 4
#define EVENT_QUEUE_LENGTH 16
#define EVENT_DISPATCH_TASK_STACK 4096
#define EVENT_DISPATCH_TASK_PRIO 5

// ��Ϣ�ṹ��
typedef struct {
    sys_event_id_t event_id;
    void* event_data;
} event_msg_t;

// ��̬ģ����Դ
static event_handler_t s_subscribers[SYS_EVENT_MAX][MAX_SUBSCRIBERS_PER_EVENT] = {0};
static os_queue_t s_event_queue = NULL;
static os_thread_t s_dispatch_thread = NULL;

// ���ķַ�������Զ������ȡ���У�ȡ���¼������ִ�лص�?
static void event_dispatch_task(void* arg) {
    event_msg_t msg;
    while (1) {
        // OS_WAIT_FOREVER ��֤����ƽ����ȫ��ռ CPU
        if (os_queue_recv(s_event_queue, &msg, OS_WAIT_FOREVER)) {
            if (msg.event_id < SYS_EVENT_MAX) {
                // ����Ѱ�Ҷ��ĸ��¼���ģ��
                for (int i = 0; i < MAX_SUBSCRIBERS_PER_EVENT; i++) {
                    if (s_subscribers[msg.event_id][i] != NULL) {
                        s_subscribers[msg.event_id][i](msg.event_id, msg.event_data);
                    }
                }
            }
        }
    }
}

bool event_bus_init(void) {
    s_event_queue = os_queue_create(EVENT_QUEUE_LENGTH, sizeof(event_msg_t));
    if (s_event_queue == NULL) return false;

    s_dispatch_thread = os_thread_create("event_task", EVENT_DISPATCH_TASK_STACK, EVENT_DISPATCH_TASK_PRIO, event_dispatch_task, NULL);
    return (s_dispatch_thread != NULL);
}

bool event_bus_subscribe(sys_event_id_t event_id, event_handler_t handler) {
    if (event_id >= SYS_EVENT_MAX || handler == NULL) return false;
    for (int i = 0; i < MAX_SUBSCRIBERS_PER_EVENT; i++) {
        if (s_subscribers[event_id][i] == NULL) {
            s_subscribers[event_id][i] = handler;
            return true;
        }
    }
    return false;
}

bool event_bus_publish(sys_event_id_t event_id, void* event_data) {
    if (s_event_queue == NULL || event_id >= SYS_EVENT_MAX) return false;
    event_msg_t msg = { .event_id = event_id, .event_data = event_data };
    // ��ǿ�Ʒ������淶�� Ͷ�ݳ�ʱ��Ϊ OS_NO_WAIT��
    return os_queue_send(s_event_queue, &msg, OS_NO_WAIT); 
}
