#ifndef HARDWARE_MOTOR_H
#define HARDWARE_MOTOR_H

#include <stdint.h>

/* This value must match MOTOR_PWM.timerCount in main.syscfg. */
#define MOTOR_PWM_PERIOD              (1600U)

/* Change either sign only when a wheel's positive count disagrees with its forward motion. */
#define MOTOR_A_ENCODER_SIGN          (-1)
#define MOTOR_B_ENCODER_SIGN          (1)
#define MOTOR_ENCODER_PHASE_A_MASK    (0x02U)
#define MOTOR_ENCODER_PHASE_B_MASK    (0x01U)

typedef enum {
    MOTOR_A = 0U,
    MOTOR_B
} Motor_Channel_t;

/* Must be called after SYSCFG_DL_init(). It stops both motors and enables encoder IRQs. */
void Motor_Init(void);

/* speed is clamped to -MOTOR_PWM_PERIOD..MOTOR_PWM_PERIOD. */
void Motor_Set(Motor_Channel_t motor, int16_t speed);
void Motor_Stop(Motor_Channel_t motor);
void Motor_StopAll(void);

/* The count is signed and accumulates A-phase rising and falling edges (x2 decoding). */
void Motor_EncoderReset(Motor_Channel_t motor);
int32_t Motor_GetEncoderCount(Motor_Channel_t motor);
/* Returns phase A in bit 1 and phase B in bit 0. */
uint8_t Motor_GetEncoderState(Motor_Channel_t motor);
/* Returns the accumulated count and then clears it. */
int32_t Motor_GetEncoderDelta(Motor_Channel_t motor);

#endif /* HARDWARE_MOTOR_H */
