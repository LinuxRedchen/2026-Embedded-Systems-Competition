#include <rtthread.h>

/* =========================
   系统初始化函数（底层）
========================= */
void robot_system_init(void);

/* 可选：ROS通信初始化 */
void ros_interface_init(void);

/* 可选：传感器初始化 */
void sensor_system_init(void);

/* =========================
   主函数入口
========================= */
int main(void)
{
    /* =========================
       1. 系统启动提示
    ========================= */
    rt_kprintf("\n===========================\n");
    rt_kprintf("   Robot Booting System    \n");
    rt_kprintf("===========================\n");

    /* =========================
       2. 基础系统初始化
    ========================= */
    robot_system_init();

    /* =========================
       3. ROS接口初始化（上位机通信）
    ========================= */
    ros_interface_init();

    /* =========================
       4. 传感器系统初始化
    ========================= */
    sensor_system_init();

    rt_kprintf("System All Modules Started\n");

    /* =========================
       5. 主线程进入低功耗循环
       RT-Thread任务交由线程管理
    ========================= */
    while (1)
    {
        /* 心跳打印（调试用，可关闭） */
        rt_kprintf("[MAIN] System Running...\n");

        rt_thread_mdelay(1000);
    }
}


void robot_system_init(void)
{
    rt_kprintf("Robot Core Init...\n");

    motor_init();        // 麦克纳姆底盘
    control_init();      // 速度闭环
    gimbal_init();       // 云台
}


void ros_interface_init(void)
{
    rt_kprintf("ROS Interface Init...\n");

    /* UART / CAN / WiFi ROS桥接 */
    // ros_uart_init();


void sensor_system_init(void)
{
    rt_kprintf("Sensor System Init...\n");

    // gps_init();
    // smoke_init();
}
}