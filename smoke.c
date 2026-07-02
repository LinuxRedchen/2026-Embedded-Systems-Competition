#include <rtthread.h>

int smoke_read(void)
{
    return 100; // ADC模拟
}

void smoke_check(void)
{
    if (smoke_read() > 300)
    {
        g_vx = 0;
        g_vy = 0;
        g_w  = 0;

        rt_kprintf("SMOKE ALERT\n");
    }
}