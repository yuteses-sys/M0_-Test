#include "Imu.h"

#include "Lsm6dsv16x.h"
#include "Software/ImuFusion.h"

static bool gImuReady;
static uint8_t gImuWhoAmI;

Imu_Status_t Imu_Init(void)
{
    gImuReady = false;
    gImuWhoAmI = 0U;

    if (LSM6DSV16X_ReadWhoAmI(&gImuWhoAmI) != LSM6DSV16X_OK ||
        gImuWhoAmI != LSM6DSV16X_WHO_AM_I_VALUE) {
        return IMU_STATUS_DEVICE_NOT_FOUND;
    }

    if (LSM6DSV16X_Init() != LSM6DSV16X_OK) {
        return IMU_STATUS_INIT_FAILED;
    }

    ImuFusion_Init();
    gImuReady = true;
    return IMU_STATUS_OK;
}

void Imu_Update(float deltaTimeSeconds)
{
    LSM6DSV16X_RawData_t rawData;

    if (!gImuReady) {
        return;
    }

    if (LSM6DSV16X_ReadRawData(&rawData) == LSM6DSV16X_OK) {
        ImuFusion_Update(&rawData, deltaTimeSeconds);
    }
}

bool Imu_IsReady(void)
{
    return gImuReady;
}

bool Imu_IsCalibrated(void)
{
    return gImuReady && (ImuFusion_IsCalibrated() != 0U);
}

void Imu_StartCalibration(uint16_t requiredSamples)
{
    if (gImuReady) {
        ImuFusion_StartCalibration(requiredSamples);
    }
}

void Imu_GetAngles(Imu_Angles_t *angles)
{
    ImuFusion_Angles_t fusionAngles;

    if (angles == 0) {
        return;
    }

    ImuFusion_GetAngles(&fusionAngles);
    angles->roll = fusionAngles.roll;
    angles->pitch = fusionAngles.pitch;
    angles->yaw = fusionAngles.yaw;
}

uint8_t Imu_GetWhoAmI(void)
{
    return gImuWhoAmI;
}
