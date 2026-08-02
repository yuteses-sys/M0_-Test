#ifndef SOFTWARE_PID_H
#define SOFTWARE_PID_H

#include <stdint.h>

typedef struct {
    float kp;
    float ki;
    float kd;
    float Target;
    float Actual;
    float Err;
    float Last_Err;
    float Integral;
    float Output;
    float Max_Output;
    float Max_Integral;
} Pid_t;

void PID_Init(Pid_t *pidSet, float kp, float ki, float kd,
              float maxOutput, float maxIntegral);
void PID_Reset(Pid_t *pidSet);
int16_t PID_Control(Pid_t *pidSet, float target, float actual);

#endif /* SOFTWARE_PID_H */
