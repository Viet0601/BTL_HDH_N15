#include <zephyr/kernel.h> //cung cấp API
#include <zephyr/sys/printk.h>

#define STACK_SIZE 1024 //Kích thước stack của mỗi thread
#define THREAD_PRIORITY 2  // Độ ưu tiên của thread

K_THREAD_STACK_DEFINE(threadA_stack, STACK_SIZE); //Cấp stack cho thread
K_THREAD_STACK_DEFINE(threadB_stack, STACK_SIZE);

struct k_thread threadA_data; //Control block cho mỗi thread
struct k_thread threadB_data;

void taskA(void *p1, void *p2, void *p3) //Hàm entry thread
{   
    int i = 0;
    while (i++ < 50) {
        printk("A running at %u ms\n", k_uptime_get_32());
        k_msleep(1);  // Thread block trong 1ms để chuyển CPU cho thread khác
    }
}

void taskB(void *p1, void *p2, void *p3)
{   
    int i = 0;
    while (i++ < 50) {
        printk("B running at %u ms\n", k_uptime_get_32()); //trả về thời gian (ms)
        k_msleep(1);
    }
}

int main(void) {
    k_thread_create(&threadA_data, threadA_stack, STACK_SIZE,
                    taskA, NULL, NULL, NULL,
                    THREAD_PRIORITY, 0, K_NO_WAIT);
    //Tạo thread với: control block, stack buffer, kt, entry function, 3 tso của entry, độ ưu tiên, option

    k_thread_create(&threadB_data, threadB_stack, STACK_SIZE,
                    taskB, NULL, NULL, NULL,
                    THREAD_PRIORITY, 0, K_NO_WAIT);

    return 0;
}
