#include <zephyr/kernel.h>
#include <zephyr/pm/pm.h>
#include <zephyr/sys/printk.h>

/*
 * Chính sách PM đơn giản:
 * Nếu CPU rảnh ≥ 200ms → chuyển sang SUSPEND_TO_IDLE
 */
void pm_policy_next_state(int32_t ticks, enum pm_state *state, int32_t *substate_id)
{
    if (ticks >= k_ms_to_ticks_ceil32(200)) {
        *state = PM_STATE_SUSPEND_TO_IDLE;
        *substate_id = 0;
    } else {
        *state = PM_STATE_ACTIVE;
        *substate_id = 0;
    }
}
