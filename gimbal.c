#include <rtthread.h>

/* =========================
   舵机角度范围定义
========================= */
#define YAW_MIN    0
#define YAW_MAX    180

#define PITCH_MIN  10
#define PITCH_MAX  170

/* =========================
   当前角度（用于平滑）
========================= */
static float current_yaw   = 90;
static float current_pitch = 90;

/* =========================
   限幅函数
========================= */
static int clamp(int val, int min, int max)
{
    if (val < min) return min;
    if (val > max) return max;
    return val;
}

/* =========================
   PWM输出接口（底层替换）
========================= */
static void servo_pwm_write(int channel, int angle)
{
    /*
     * channel:
     * 0 = yaw
     * 1 = pitch
     */

    // TODO: 替换为PSoC PWM寄存器输出
}

/* =========================
   云台初始化
========================= */
void gimbal_init(void)
{
    rt_kprintf("[GIMBAL] Init Start...\n");

    current_yaw = 90;
    current_pitch = 90;

    servo_pwm_write(0, 90);
    servo_pwm_write(1, 90);

    rt_kprintf("[GIMBAL] Ready\n");
}



void gimbal_set(int yaw, int pitch)
{
    /* =========================
       1. 限幅保护
    ========================= */
    yaw   = clamp(yaw,   YAW_MIN,   YAW_MAX);
    pitch = clamp(pitch, PITCH_MIN, PITCH_MAX);

    /* =========================
       2. 平滑控制（防抖）
    ========================= */
    current_yaw   = current_yaw   * 0.7f + yaw   * 0.3f;
    current_pitch = current_pitch * 0.7f + pitch * 0.3f;

    /* =========================
       3. PWM输出
    ========================= */
    servo_pwm_write(0, (int)current_yaw);
    servo_pwm_write(1, (int)current_pitch);

    rt_kprintf("[GIMBAL] Yaw:%d Pitch:%d\n",
               (int)current_yaw,
               (int)current_pitch);
}