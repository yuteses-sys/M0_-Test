#ifndef SOFTWARE_IMU_FUSION_H
#define SOFTWARE_IMU_FUSION_H

#include "Hardware/Lsm6dsv16x.h"

typedef struct {
    float roll;
    float pitch;
    float yaw;
} ImuFusion_Angles_t;

void ImuFusion_Init(void);
void ImuFusion_StartCalibration(uint16_t requiredSamples);
void ImuFusion_Update(const LSM6DSV16X_RawData_t *rawData, float deltaTimeSeconds);
void ImuFusion_GetAngles(ImuFusion_Angles_t *angles);
uint16_t ImuFusion_GetCalibrationSampleCount(void);
uint16_t ImuFusion_GetCalibrationRequiredSamples(void);
uint8_t ImuFusion_IsCalibrated(void);

#endif /* SOFTWARE_IMU_FUSION_H */
