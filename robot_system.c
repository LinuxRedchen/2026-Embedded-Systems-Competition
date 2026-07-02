#include <rtthread.h>

/* =========================
   外部系统初始化接口
========================= */
void robot_system_init(void);

/* ROS通信接口（预留） */
void ros_interface_init(void);

/* 传感器系统初始化（预留） */
void sensor_system_init(void);

/* =========================
   系统状态标志
========================= */
static int system_ready = 0;

/* =========================
   主函数
========================= */
int main(void)
{
    rt_kprintf("\n=================================\n");
    rt_kprintf("   Patrol Robot Boot System      \n");
    rt_kprintf("=================================\n");

    /* =========================
       1. 核心系统初始化
    ========================= */
    robot_system_init();

    /* =========================
       2. ROS通信初始化（上位机）
    ========================= */
    ros_interface_init();

    /* =========================
       3. 传感器初始化
    ========================= */
    sensor_system_init();

    system_ready = 1;

    rt_kprintf("[MAIN] System Initialization Complete\n");

    /* =========================
       4. 主循环（心跳 + 监控）
    ========================= */
    while (1)
    {
        if (system_ready)
        {
            rt_kprintf("[HEARTBEAT] Robot Running...\n");
        }
        else
        {
            rt_kprintf("[ERROR] System Not Ready!\n");
        }

        rt_thread_mdelay(1000);
    }
}



void robot_system_init(void)
{
    rt_kprintf("[INIT] Robot Core System...\n");

    motor_init();        // 麦克纳姆轮底盘
    control_init();      // PID闭环控制线程
    gimbal_init();       // 云台系统
    gps_init();          // GPS定位
    smoke_init();        // 烟雾传感器

    rt_kprintf("[INIT] Core System Ready\n");
}


void ros_interface_init(void)
{
    rt_kprintf("[INIT] ROS Interface...\n");

    /* UART / WiFi / CAN ROS桥接 */
    // ros_uart_init();
}



void sensor_system_init(void)
{
    rt_kprintf("[INIT] Sensor System...\n");

    // gps_init();
    // smoke_init();
}