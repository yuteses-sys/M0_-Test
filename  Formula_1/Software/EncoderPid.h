#ifndef SOFTWARE_ENCODER_PID_H
#define SOFTWARE_ENCODER_PID_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    bool enabled;
    int32_t leftTarget;
    int32_t rightTarget;
    int32_t leftActual;
    int32_t rightActual;
    int16_t leftOutput;
    int16_t rightOutput;
} EncoderPid_Status_t;

/* Must be called after Motor_Init(). The controller is disabled after init. */
void EncoderPid_Init(void);

/* The target is the encoder delta expected during one 20 ms control period. */
void EncoderPid_SetEqualTarget(int32_t target);

/* Enabling and disabling both reset the PID states and encoder deltas. */
void EncoderPid_SetEnabled(bool enable);

/*
 * Call exactly once per nominal 20 ms period from the main loop.
 * A non-zero target starts the controller and drives both wheels at the same
 * encoder-delta target. Passing zero stops both motors.
 */
void EncoderPid_Run(int32_t target);

/* Copies the most recent controller state for debug display. */
void EncoderPid_GetStatus(EncoderPid_Status_t *status);

#endif /* SOFTWARE_ENCODER_PID_H */
