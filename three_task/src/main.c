/*
 * ============================================================
 *  YÊU CẦU 1 – XÂY DỰNG ỨNG DỤNG 3 TASK
 * ------------------------------------------------------------
 *  - Tạo 3 task chính:
 *      1) sensor_task  : Đọc dữ liệu (dạng mô phỏng)
 *      2) process_task : Xử lý dữ liệu
 *      3) send_task    : In log / gửi dữ liệu
 *
 *  - Mỗi task có:
 *      • Mức ưu tiên (priority) riêng
 *      • Chu kỳ thực thi riêng
 *
 *  - Sử dụng k_sleep() để mô phỏng việc chờ theo chu kỳ task.
 *
 * ============================================================
 *
 *  YÊU CẦU 2 – POWER MANAGEMENT & TICKLESS MODE
 * ------------------------------------------------------------
 *  - Bật các tính năng:
 *      • CONFIG_PM
 *      • CONFIG_TICKLESS_KERNEL
 *
 *  - Ghi log trạng thái: “sleep” / “wake”.
 *
 *  - Đo thời gian CPU “awake” bằng timestamp:
 *      • Lấy mốc thời gian khi system wake
 *      • Lấy mốc khi system ngủ
 *      • Tính toán tổng thời gian CPU thức (active time)
 *
 * ============================================================
 */


#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(main, 3);

/* Thời gian (ms) cho các task */
#define SENSOR_PERIOD   1000
#define PROCESS_PERIOD  1500
#define SEND_PERIOD     2000

#define SENSOR_PRIO 3
#define PROCESS_PRIO 2
#define SEND_PRIO 1

/* Stack */
#define STACK_SIZE 1024

/* Dữ liệu chia sẻ */
static int sensor_data = 0;
static int processed_data = 0;

/* === Sensor Task === */
void sensor_task(void *a, void *b, void *c)
{
    while (1) {
        sensor_data = (sensor_data + 1) % 100;
        LOG_INF("[Sensor] Data = %d", sensor_data);
        k_sleep(K_MSEC(SENSOR_PERIOD));
    }
}

/* === Process Task === */
void process_task(void *a, void *b, void *c)
{
    while (1) {
        processed_data = sensor_data * 2;
        LOG_INF("[Process] Processed = %d", processed_data);
        k_sleep(K_MSEC(PROCESS_PERIOD));
    }
}

/* === Send Task === */
void send_task(void *a, void *b, void *c)
{
    int counter = 0;
    while (1) {
        LOG_INF("[Send] Sending packet #%d (data=%d)", ++counter, processed_data);
        k_sleep(K_MSEC(SEND_PERIOD));
    }
}

/* === Thread định nghĩa === */
K_THREAD_STACK_DEFINE(sensor_stack, STACK_SIZE);
K_THREAD_STACK_DEFINE(process_stack, STACK_SIZE);
K_THREAD_STACK_DEFINE(send_stack, STACK_SIZE);

static struct k_thread sensor_thread;
static struct k_thread process_thread;
static struct k_thread send_thread;

/* === Task mô phỏng chu kỳ sleep/wake CPU === */
void pm_simulator_task(void *a, void *b, void *c)
{
    int cycle = 0;
    while (1) {
        LOG_INF("[PM] → CPU awake (cycle %d)", ++cycle);
        k_sleep(K_MSEC(800));  // thời gian CPU "hoạt động"
        LOG_INF("[PM] → CPU going to sleep...");
        k_sleep(K_MSEC(1200)); // thời gian CPU "ngủ"
    }
}

K_THREAD_STACK_DEFINE(pm_stack, STACK_SIZE);
static struct k_thread pm_thread;

/* === Main === */
void main(void)
{
    LOG_INF("=== Zephyr Multitask + PM (sleep/wake simulation) ===");

    k_thread_create(&sensor_thread, sensor_stack, STACK_SIZE,
                    sensor_task, NULL, NULL, NULL,
                    SENSOR_PRIO, 0, K_NO_WAIT);

    k_thread_create(&process_thread, process_stack, STACK_SIZE,
                    process_task, NULL, NULL, NULL,
                    PROCESS_PRIO, 0, K_NO_WAIT);

    k_thread_create(&send_thread, send_stack, STACK_SIZE,
                    send_task, NULL, NULL, NULL,
                    SEND_PRIO, 0, K_NO_WAIT);

    k_thread_create(&pm_thread, pm_stack, STACK_SIZE,
                    pm_simulator_task, NULL, NULL, NULL,
                    4, 0, K_NO_WAIT);
}
