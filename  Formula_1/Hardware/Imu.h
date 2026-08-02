#ifndef HARDWARE_IMU_H
#define HARDWARE_IMU_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    IMU_STATUS_OK = 0U,
    IMU_STATUS_DEVICE_NOT_FOUND,
    IMU_STATUS_INIT_FAILED
} Imu_Status_t;

typedef struct {
    float roll;
    float pitch;
    float yaw;
} Imu_Angles_t;

/* Must be called after SYSCFG_DL_init(). */
Imu_Status_t Imu_Init(void);

/* Reads the sensor and updates the internal attitude estimate. */
void Imu_Update(float deltaTimeSeconds);

bool Imu_IsReady(void);
bool Imu_IsCalibrated(void);
void Imu_StartCalibration(uint16_t requiredSamples);
void Imu_GetAngles(Imu_Angles_t *angles);
uint8_t Imu_GetWhoAmI(void);

#endif /* HARDWARE_IMU_H */
