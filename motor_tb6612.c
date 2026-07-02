#include <project.h>



/* FL */
#define FL_IN1_Write(x)  Pin_FL_IN1_Write(x)
#define FL_IN2_Write(x)  Pin_FL_IN2_Write(x)
#define FL_PWM_Write(x)  PWM_FL_WriteCompare(x)

/* FR */
#define FR_IN1_Write(x)  Pin_FR_IN1_Write(x)
#define FR_IN2_Write(x)  Pin_FR_IN2_Write(x)
#define FR_PWM_Write(x)  PWM_FR_WriteCompare(x)

/* BL */
#define BL_IN1_Write(x)  Pin_BL_IN1_Write(x)
#define BL_IN2_Write(x)  Pin_BL_IN2_Write(x)
#define BL_PWM_Write(x)  PWM_BL_WriteCompare(x)

/* BR */
#define BR_IN1_Write(x)  Pin_BR_IN1_Write(x)
#define BR_IN2_Write(x)  Pin_BR_IN2_Write(x)
#define BR_PWM_Write(x)  PWM_BR_WriteCompare(x)


void motor_init(void)
{
    PWM_FL_Start();
    PWM_FR_Start();
    PWM_BL_Start();
    PWM_BR_Start();
}


static void motor_single(int in1, int in2, int pwm)
{
    (void)in1;
    (void)in2;
    (void)pwm;
}


void motor_set(float fl, float fr, float bl, float br)
{
    PWM_FL_WriteCompare((int)fl);
    PWM_FR_WriteCompare((int)fr);
    PWM_BL_WriteCompare((int)bl);
    PWM_BR_WriteCompare((int)br);
}