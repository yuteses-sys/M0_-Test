#include "pid.h"

static float PID_Clamp(float value, float limit)
{
    if (limit <= 0.0f) {
        return 0.0f;
    }
    if (value > limit) {
        return limit;
    }
    if (value < -limit) {
        return -limit;
    }
    return value;
}

void PID_Init(Pid_t *pidSet, float kp, float ki, float kd,
              float maxOutput, float maxIntegral)
{
    if (pidSet == 0) {
        return;
    }

    pidSet->kp = kp;
    pidSet->ki = ki;
    pidSet->kd = kd;
    pidSet->Max_Output = (maxOutput < 0.0f) ? -maxOutput : maxOutput;
    pidSet->Max_Integral = (maxIntegral < 0.0f) ? -maxIntegral : maxIntegral;
    PID_Reset(pidSet);
}

void PID_Reset(Pid_t *pidSet)
{
    if (pidSet == 0) {
        return;
    }

    pidSet->Target = 0.0f;
    pidSet->Actual = 0.0f;
    pidSet->Err = 0.0f;
    pidSet->Last_Err = 0.0f;
    pidSet->Integral = 0.0f;
    pidSet->Output = 0.0f;
}

int16_t PID_Control(Pid_t *pidSet, float target, float actual)
{
    float derivative;

    if (pidSet == 0) {
        return 0;
    }

    pidSet->Target = target;
    pidSet->Actual = actual;
    pidSet->Err = target - actual;
    pidSet->Integral = PID_Clamp(pidSet->Integral + pidSet->Err,
                                 pidSet->Max_Integral);
    derivative = pidSet->Err - pidSet->Last_Err;
    pidSet->Output = pidSet->kp * pidSet->Err +
                     pidSet->ki * pidSet->Integral +
                     pidSet->kd * derivative;
    pidSet->Output = PID_Clamp(pidSet->Output, pidSet->Max_Output);
    pidSet->Last_Err = pidSet->Err;

    return (int16_t) pidSet->Output;
}
