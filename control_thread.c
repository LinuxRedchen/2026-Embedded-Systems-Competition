#include <rtthread.h>
#include <math.h>

/* =========================
   外部函数（底盘接口）
========================= */
extern void mecanum_inverse(float vx, float vy, float w,
                            float *fl, float *fr,
                            float *bl, float *br);

extern void motor_set(float fl, float fr, float bl, float br);

/* =========================
   全局速度（ROS输入）
========================= */
float g_vx = 0;
float g_vy = 0;
float g_w  = 0;

/* =========================
   安全参数（限幅）
========================= */
#define MAX_VX  1.0f
#define MAX_VY  1.0f
#define MAX_W   1.5f

/* =========================
   平滑控制参数（防抖）
========================= */
static float last_vx = 0;
static float last_vy = 0;
static float last_w  = 0;

#define ALPHA 0.2f   // 滤波系数

/* =========================
   限幅函数
========================= */
static float clamp(float v, float max)
{
    if (v >  max) return  max;
    if (v < -max) return -max;
    return v;
}

/* =========================
   低通滤波（速度平滑）
========================= */
static float low_pass(float last, float current)
{
    return ALPHA * current + (1 - ALPHA) * last;
}

/* =========================
   控制线程
========================= */
static void control_thread(void *p)
{
    float fl, fr, bl, br;

    while (1)
    {
        /* =========================
           1. 限幅保护
        ========================= */
        float vx = clamp(g_vx, MAX_VX);
        float vy = clamp(g_vy, MAX_VY);
        float w  = clamp(g_w,  MAX_W);

        /* =========================
           2. 低通滤波（防抖）
        ========================= */
        vx = low_pass(last_vx, vx);
        vy = low_pass(last_vy, vy);
        w  = low_pass(last_w,  w);

        last_vx = vx;
        last_vy = vy;
        last_w  = w;

        /* =========================
           3. 安全停车逻辑
        ========================= */
        if (fabs(vx) < 0.01f &&
            fabs(vy) < 0.01f &&
            fabs(w)  < 0.01f)
        {
            motor_set(0, 0, 0, 0);
            rt_thread_mdelay(10);
            continue;
        }

        /* =========================
           4. 麦克纳姆轮运动学
        ========================= */
        mecanum_inverse(vx, vy, w,
                        &fl, &fr, &bl, &br);

        /* =========================
           5. 输出到电机
        ========================= */
        motor_set(fl, fr, bl, br);

        /* =========================
           6. 控制频率 100Hz
        ========================= */
        rt_thread_mdelay(10);
    }
}

/* =========================
   初始化入口
========================= */
int control_init(void)
{
    rt_thread_t tid = rt_thread_create(
        "ctrl",
        control_thread,
        RT_NULL,
        2048,
        15,
        10);

    if (tid != RT_NULL)
    {
        rt_thread_startup(tid);
        rt_kprintf("Control Thread Started\n");
    }
    else
    {
        rt_kprintf("Control Thread Failed\n");
    }

    return 0;
}

/* 自动初始化（RT-Thread启动调用） */
INIT_APP_EXPORT(control_init);