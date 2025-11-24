#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#define STACK_SIZE 1024
#define HIGH_PRIORITY 1
#define LOW_PRIORITY 3

K_THREAD_STACK_DEFINE(threadA_stack, STACK_SIZE);
K_THREAD_STACK_DEFINE(threadB_stack, STACK_SIZE);

struct k_thread threadA_data;
struct k_thread threadB_data;

void taskA(void *p1, void *p2, void *p3)
{
    int i = 0;
    while (i++ < 10) {
        printk(">> A (HIGH) running [%02d] @ %u ms\n",
               i, k_uptime_get_32());
        k_busy_wait(20000);  // 20ms CPU burst (không ngủ)
        k_msleep(50); // Ngủ ngắn để B tranh thủ
    }
}

void taskB(void *p1, void *p2, void *p3)
{
    int i = 0;
    while (i++ < 200) {
        printk("   B (LOW) running [%03d] @ %u ms\n",
               i, k_uptime_get_32());
        k_busy_wait(5000); // Giả lập CPU work
    }
}

int main(void)
{
    printk("\n=== PRIORITY PREEMPTIVE DEMO ===\n");

    k_thread_create(&threadA_data, threadA_stack, STACK_SIZE,
                    taskA, NULL, NULL, NULL,
                    HIGH_PRIORITY, 0, K_NO_WAIT);

    k_thread_create(&threadB_data, threadB_stack, STACK_SIZE,
                    taskB, NULL, NULL, NULL,
                    LOW_PRIORITY, 0, K_NO_WAIT);

    return 0;
}
