#include <string.h>
#include <stdio.h>

/* =========================
   ROS控制变量（全局）
========================= */
extern float g_vx;
extern float g_vy;
extern float g_w;

extern float g_yaw;
extern float g_pitch;

/* =========================
   安全参数
========================= */
#define MAX_VX     1.0f
#define MAX_VY     1.0f
#define MAX_W      1.5f

/* =========================
   ROS数据解析函数
   输入格式：
   vx,vy,w,yaw,pitch
========================= */
void ros_parse(char *buf)
{
    float vx, vy, w, yaw, pitch;

    /* =========================
       解析数据
    ========================= */
    int ret = sscanf(buf, "%f,%f,%f,%f,%f",
                     &vx, &vy, &w, &yaw, &pitch);

    if (ret != 5)
    {
        /* 数据错误 → 立即停车保护 */
        g_vx = 0;
        g_vy = 0;
        g_w  = 0;
        return;
    }

    /* =========================
       限幅保护（防止ROS异常）
    ========================= */
    if (vx >  MAX_VX) vx =  MAX_VX;
    if (vx < -MAX_VX) vx = -MAX_VX;

    if (vy >  MAX_VY) vy =  MAX_VY;
    if (vy < -MAX_VY) vy = -MAX_VY;

    if (w  >  MAX_W)  w  =  MAX_W;
    if (w  < -MAX_W)  w  = -MAX_W;

    /* =========================
       写入控制变量
    ========================= */
    g_vx = vx;
    g_vy = vy;
    g_w  = w;

    g_yaw   = yaw;
    g_pitch = pitch;
}