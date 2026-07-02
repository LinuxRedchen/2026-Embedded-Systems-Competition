#include <math.h>

/* =========================
   麦克纳姆轮逆运动学（增强版）
   vx：前进/后退
   vy：左右平移
   w ：旋转角速度
========================= */

/* 轮距/轴距比例参数（可调） */
#define L 1.0f
#define W 1.0f

/* 最大输出限制（防止PWM溢出） */
#define MAX_PWM 100.0f

/* =========================
   归一化函数
========================= */
static void normalize(float *fl, float *fr,
                       float *bl, float *br)
{
    float max = fabs(*fl);

    if (fabs(*fr) > max) max = fabs(*fr);
    if (fabs(*bl) > max) max = fabs(*bl);
    if (fabs(*br) > max) max = fabs(*br);

    if (max > 1.0f)
    {
        *fl /= max;
        *fr /= max;
        *bl /= max;
        *br /= max;
    }
}

/* =========================
   麦克纳姆逆运动学核心
========================= */
void mecanum_inverse(float vx, float vy, float w,
                     float *fl, float *fr,
                     float *bl, float *br)
{
    /* 1️⃣ 基本运动学模型 */
    *fl = vx - vy - (L + W) * w;
    *fr = vx + vy + (L + W) * w;
    *bl = vx + vy - (L + W) * w;
    *br = vx - vy + (L + W) * w;

    /* 2️⃣ 归一化处理（防止超限） */
    normalize(fl, fr, bl, br);

    /* 3️⃣ 映射到PWM范围（0~100） */
    *fl *= MAX_PWM;
    *fr *= MAX_PWM;
    *bl *= MAX_PWM;
    *br *= MAX_PWM;
}