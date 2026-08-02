#include "EncoderPid.h"

#include "Hardware/Motor.h"
#include "pid.h"

#define ENCODER_PID_LEFT_KP            (6.0f)
#define ENCODER_PID_LEFT_KI            (0.0f)
#define ENCODER_PID_LEFT_KD            (0.0f)
#define ENCODER_PID_RIGHT_KP           (6.0f)
#define ENCODER_PID_RIGHT_KI           (0.0f)
#define ENCODER_PID_RIGHT_KD           (0.0f)
#define ENCODER_PID_BASE_OUTPUT        (270)
#define ENCODER_PID_MAX_OUTPUT         (400.0f)
#define ENCODER_PID_MAX_CORRECTION     (100.0f)
#define ENCODER_PID_MAX_INTEGRAL       (0.0f)

static Pid_t gEncoderPidLeft;
static Pid_t gEncoderPidRight;
static EncoderPid_Status_t gEncoderPidStatus;

static int16_t EncoderPid_ApplyOutput(int32_t target, int16_t correction)
{
    int32_t output;

    if (target > 0) {
        output = ENCODER_PID_BASE_OUTPUT + correction;
    } else if (target < 0) {
        output = -ENCODER_PID_BASE_OUTPUT + correction;
    } else {
        return 0;
    }

    if (output > (int32_t) ENCODER_PID_MAX_OUTPUT) {
        output = (int32_t) ENCODER_PID_MAX_OUTPUT;
    } else if (output < -(int32_t) ENCODER_PID_MAX_OUTPUT) {
        output = -(int32_t) ENCODER_PID_MAX_OUTPUT;
    }

    return (int16_t) output;
}

static void EncoderPid_ResetState(void)
{
    PID_Reset(&gEncoderPidLeft);
    PID_Reset(&gEncoderPidRight);

    Motor_EncoderReset(MOTOR_A);
    Motor_EncoderReset(MOTOR_B);

    gEncoderPidStatus.leftActual = 0;
    gEncoderPidStatus.rightActual = 0;
    gEncoderPidStatus.leftOutput = 0;
    gEncoderPidStatus.rightOutput = 0;
}

void EncoderPid_Init(void)
{
    PID_Init(&gEncoderPidLeft,
             ENCODER_PID_LEFT_KP,
             ENCODER_PID_LEFT_KI,
             ENCODER_PID_LEFT_KD,
             ENCODER_PID_MAX_CORRECTION,
             ENCODER_PID_MAX_INTEGRAL);
    PID_Init(&gEncoderPidRight,
             ENCODER_PID_RIGHT_KP,
             ENCODER_PID_RIGHT_KI,
             ENCODER_PID_RIGHT_KD,
             ENCODER_PID_MAX_CORRECTION,
             ENCODER_PID_MAX_INTEGRAL);

    gEncoderPidStatus.enabled = false;
    gEncoderPidStatus.leftTarget = 0;
    gEncoderPidStatus.rightTarget = 0;
    EncoderPid_ResetState();
    Motor_StopAll();
}

void EncoderPid_SetEqualTarget(int32_t target)
{
    gEncoderPidStatus.leftTarget = target;
    gEncoderPidStatus.rightTarget = target;
}

void EncoderPid_SetEnabled(bool enable)
{
    if (gEncoderPidStatus.enabled == enable) {
        if (!enable) {
            EncoderPid_ResetState();
            Motor_StopAll();
        }
        return;
    }

    gEncoderPidStatus.enabled = enable;
    EncoderPid_ResetState();

    if (!enable) {
        Motor_StopAll();
    }
}

static void EncoderPid_Update20ms(void)
{
    if (!gEncoderPidStatus.enabled) {
        return;
    }

    gEncoderPidStatus.leftActual = Motor_GetEncoderDelta(MOTOR_A);
    gEncoderPidStatus.rightActual = Motor_GetEncoderDelta(MOTOR_B);

    gEncoderPidStatus.leftOutput = PID_Control(
        &gEncoderPidLeft,
        (float) gEncoderPidStatus.leftTarget,
        (float) gEncoderPidStatus.leftActual);
    gEncoderPidStatus.rightOutput = PID_Control(
        &gEncoderPidRight,
        (float) gEncoderPidStatus.rightTarget,
        (float) gEncoderPidStatus.rightActual);

    gEncoderPidStatus.leftOutput = EncoderPid_ApplyOutput(
        gEncoderPidStatus.leftTarget,
        gEncoderPidStatus.leftOutput);
    gEncoderPidStatus.rightOutput = EncoderPid_ApplyOutput(
        gEncoderPidStatus.rightTarget,
        gEncoderPidStatus.rightOutput);

    Motor_Set(MOTOR_A, gEncoderPidStatus.leftOutput);
    Motor_Set(MOTOR_B, gEncoderPidStatus.rightOutput);
}

void EncoderPid_Run(int32_t target)
{
    if (target == 0) {
        EncoderPid_SetEnabled(false);
        return;
    }

    if ((gEncoderPidStatus.leftTarget != target) ||
        (gEncoderPidStatus.rightTarget != target)) {
        EncoderPid_SetEqualTarget(target);
    }

    if (!gEncoderPidStatus.enabled) {
        EncoderPid_SetEnabled(true);
    }

    EncoderPid_Update20ms();
}

void EncoderPid_GetStatus(EncoderPid_Status_t *status)
{
    if (status == 0) {
        return;
    }

    *status = gEncoderPidStatus;
}
