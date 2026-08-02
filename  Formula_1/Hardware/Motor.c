#include "Motor.h"

#include "ti_msp_dl_config.h"

static volatile int32_t gMotorEncoderCount[2];

static uint32_t Motor_EnterCritical(void)
{
    uint32_t primask = __get_PRIMASK();

    __disable_irq();
    return primask;
}

static void Motor_ExitCritical(uint32_t primask)
{
    __set_PRIMASK(primask);
}

static bool Motor_IsValidChannel(Motor_Channel_t motor)
{
    return ((uint32_t) motor <= (uint32_t) MOTOR_B);
}

static void Motor_SetDirection(Motor_Channel_t motor, int8_t direction)
{
    if (motor == MOTOR_A) {
        if (direction > 0) {
            DL_GPIO_clearPins(GPIO_MOTOR_PORT, GPIO_MOTOR_MOTOR_AIN1_PIN);
            DL_GPIO_setPins(GPIO_MOTOR_PORT, GPIO_MOTOR_MOTOR_AIN2_PIN);
        } else if (direction < 0) {
            DL_GPIO_setPins(GPIO_MOTOR_PORT, GPIO_MOTOR_MOTOR_AIN1_PIN);
            DL_GPIO_clearPins(GPIO_MOTOR_PORT, GPIO_MOTOR_MOTOR_AIN2_PIN);
        } else {
            DL_GPIO_clearPins(GPIO_MOTOR_PORT,
                              GPIO_MOTOR_MOTOR_AIN1_PIN |
                              GPIO_MOTOR_MOTOR_AIN2_PIN);
        }
    } else {
        if (direction > 0) {
            DL_GPIO_setPins(GPIO_MOTOR_PORT, GPIO_MOTOR_MOTOR_BIN1_PIN);
            DL_GPIO_clearPins(GPIO_MOTOR_PORT, GPIO_MOTOR_MOTOR_BIN2_PIN);
        } else if (direction < 0) {
            DL_GPIO_clearPins(GPIO_MOTOR_PORT, GPIO_MOTOR_MOTOR_BIN1_PIN);
            DL_GPIO_setPins(GPIO_MOTOR_PORT, GPIO_MOTOR_MOTOR_BIN2_PIN);
        } else {
            DL_GPIO_clearPins(GPIO_MOTOR_PORT,
                              GPIO_MOTOR_MOTOR_BIN1_PIN |
                              GPIO_MOTOR_MOTOR_BIN2_PIN);
        }
    }
}

static void Motor_SetPwm(Motor_Channel_t motor, uint16_t duty)
{
    uint16_t compareValue;

    if (duty > MOTOR_PWM_PERIOD) {
        duty = MOTOR_PWM_PERIOD;
    }

    /* The SysConfig PWM output is active for the counter interval from the
     * compare value to the period. Convert the public duty value so that
     * duty = 0 is off and duty = MOTOR_PWM_PERIOD is fully on. */
    compareValue = MOTOR_PWM_PERIOD - duty;

    DL_TimerA_setCaptureCompareValue(
        MOTOR_PWM_INST, compareValue,
        (motor == MOTOR_A) ? GPIO_MOTOR_PWM_C0_IDX : GPIO_MOTOR_PWM_C1_IDX);
}

uint8_t Motor_GetEncoderState(Motor_Channel_t motor)
{
    uint32_t levels;
    uint32_t phaseAPin;
    uint32_t phaseBPin;

    if (!Motor_IsValidChannel(motor)) {
        return 0U;
    }

    if (motor == MOTOR_A) {
        phaseAPin = GPIO_ENCODER_ENCODER_A_A_PIN;
        phaseBPin = GPIO_ENCODER_ENCODER_A_B_PIN;
        levels = DL_GPIO_readPins(GPIO_ENCODER_ENCODER_A_A_PORT,
                                  phaseAPin | phaseBPin);
    } else {
        phaseAPin = GPIO_ENCODER_ENCODER_B_A_PIN;
        phaseBPin = GPIO_ENCODER_ENCODER_B_B_PIN;
        levels = DL_GPIO_readPins(GPIO_ENCODER_ENCODER_B_A_PORT,
                                  phaseAPin | phaseBPin);
    }

    return (uint8_t) (((levels & phaseAPin) != 0U ?
                       MOTOR_ENCODER_PHASE_A_MASK : 0U) |
                      ((levels & phaseBPin) != 0U ?
                       MOTOR_ENCODER_PHASE_B_MASK : 0U));
}

static void Motor_AccumulateEncoder(Motor_Channel_t motor, int32_t delta)
{
    if (delta > 0) {
        if (gMotorEncoderCount[motor] < INT32_MAX) {
            gMotorEncoderCount[motor]++;
        }
    } else if ((delta < 0) &&
               (gMotorEncoderCount[motor] > INT32_MIN)) {
        gMotorEncoderCount[motor]--;
    }
}

static void Motor_UpdateEncoder(Motor_Channel_t motor)
{
    uint8_t state = Motor_GetEncoderState(motor);
    bool phaseA = (state & MOTOR_ENCODER_PHASE_A_MASK) != 0U;
    bool phaseB = (state & MOTOR_ENCODER_PHASE_B_MASK) != 0U;
    int32_t delta = (phaseA == phaseB) ? -1 : 1;

    delta *= (motor == MOTOR_A) ?
        MOTOR_A_ENCODER_SIGN : MOTOR_B_ENCODER_SIGN;
    Motor_AccumulateEncoder(motor, delta);
}

void Motor_Init(void)
{
    uint32_t primask = Motor_EnterCritical();

    gMotorEncoderCount[MOTOR_A] = 0;
    gMotorEncoderCount[MOTOR_B] = 0;
    Motor_ExitCritical(primask);

    Motor_StopAll();
    DL_GPIO_clearInterruptStatus(GPIO_ENCODER_ENCODER_A_A_PORT,
                                 GPIO_ENCODER_ENCODER_A_A_PIN);
    DL_GPIO_clearInterruptStatus(GPIO_ENCODER_ENCODER_B_A_PORT,
                                 GPIO_ENCODER_ENCODER_B_A_PIN);
    NVIC_ClearPendingIRQ(GPIO_ENCODER_GPIOA_INT_IRQN);
    NVIC_ClearPendingIRQ(GPIO_ENCODER_GPIOB_INT_IRQN);
    NVIC_EnableIRQ(GPIO_ENCODER_GPIOA_INT_IRQN);
    NVIC_EnableIRQ(GPIO_ENCODER_GPIOB_INT_IRQN);
}

void Motor_Set(Motor_Channel_t motor, int16_t speed)
{
    uint16_t duty;
    int8_t direction;

    if (!Motor_IsValidChannel(motor)) {
        return;
    }

    if (speed > (int16_t) MOTOR_PWM_PERIOD) {
        speed = (int16_t) MOTOR_PWM_PERIOD;
    } else if (speed < -(int16_t) MOTOR_PWM_PERIOD) {
        speed = -(int16_t) MOTOR_PWM_PERIOD;
    }

    if (speed > 0) {
        direction = 1;
        duty = (uint16_t) speed;
    } else if (speed < 0) {
        direction = -1;
        duty = (uint16_t) (-speed);
    } else {
        direction = 0;
        duty = 0U;
    }

    Motor_SetPwm(motor, duty);
    Motor_SetDirection(motor, direction);
}

void Motor_Stop(Motor_Channel_t motor)
{
    Motor_Set(motor, 0);
}

void Motor_StopAll(void)
{
    Motor_Stop(MOTOR_A);
    Motor_Stop(MOTOR_B);
}

void Motor_EncoderReset(Motor_Channel_t motor)
{
    uint32_t primask;

    if (!Motor_IsValidChannel(motor)) {
        return;
    }

    primask = Motor_EnterCritical();
    gMotorEncoderCount[motor] = 0;
    Motor_ExitCritical(primask);
}

int32_t Motor_GetEncoderCount(Motor_Channel_t motor)
{
    int32_t count;
    uint32_t primask;

    if (!Motor_IsValidChannel(motor)) {
        return 0;
    }

    primask = Motor_EnterCritical();
    count = gMotorEncoderCount[motor];
    Motor_ExitCritical(primask);
    return count;
}

int32_t Motor_GetEncoderDelta(Motor_Channel_t motor)
{
    int32_t count;
    uint32_t primask;

    if (!Motor_IsValidChannel(motor)) {
        return 0;
    }

    primask = Motor_EnterCritical();
    count = gMotorEncoderCount[motor];
    gMotorEncoderCount[motor] = 0;
    Motor_ExitCritical(primask);
    return count;
}

void GROUP1_IRQHandler(void)
{
    uint32_t encoderAStatus;
    uint32_t encoderBStatus;

    encoderAStatus = DL_GPIO_getEnabledInterruptStatus(
        GPIO_ENCODER_ENCODER_A_A_PORT, GPIO_ENCODER_ENCODER_A_A_PIN);
    encoderBStatus = DL_GPIO_getEnabledInterruptStatus(
        GPIO_ENCODER_ENCODER_B_A_PORT, GPIO_ENCODER_ENCODER_B_A_PIN);

    if ((encoderAStatus & GPIO_ENCODER_ENCODER_A_A_PIN) != 0U) {
        DL_GPIO_clearInterruptStatus(GPIO_ENCODER_ENCODER_A_A_PORT,
                                     GPIO_ENCODER_ENCODER_A_A_PIN);
        Motor_UpdateEncoder(MOTOR_A);
    }

    if ((encoderBStatus & GPIO_ENCODER_ENCODER_B_A_PIN) != 0U) {
        DL_GPIO_clearInterruptStatus(GPIO_ENCODER_ENCODER_B_A_PORT,
                                     GPIO_ENCODER_ENCODER_B_A_PIN);
        Motor_UpdateEncoder(MOTOR_B);
    }
}
