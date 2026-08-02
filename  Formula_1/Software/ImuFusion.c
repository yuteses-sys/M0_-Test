#include "ImuFusion.h"

#include <math.h>
#include <stdbool.h>

#define IMU_FUSION_GYRO_DPS_PER_LSB  (0.0175f)
#define IMU_FUSION_ACCEL_G_PER_LSB   (0.000122f)
#define IMU_FUSION_RAD_TO_DEG        (57.2957795f)
#define IMU_FUSION_COMPLEMENTARY_GAIN (0.98f)
#define IMU_FUSION_DEFAULT_CALIBRATION_SAMPLES (1000U)
#define IMU_FUSION_STATIONARY_GYRO_DPS (2.0f)
#define IMU_FUSION_STATIONARY_ACCEL_MIN_G (0.85f)
#define IMU_FUSION_STATIONARY_ACCEL_MAX_G (1.15f)
#define IMU_FUSION_BIAS_TRACKING_GAIN (0.002f)

static ImuFusion_Angles_t gImuAngles;
static bool gImuInitialized;
static float gGyroBiasX;
static float gGyroBiasY;
static float gGyroBiasZ;
static float gGyroBiasSumX;
static float gGyroBiasSumY;
static float gGyroBiasSumZ;
static uint16_t gCalibrationSamples;
static uint16_t gCalibrationRequiredSamples;
static bool gCalibrated;

static float ImuFusion_WrapAngle(float angle)
{
    while (angle > 180.0f) {
        angle -= 360.0f;
    }
    while (angle <= -180.0f) {
        angle += 360.0f;
    }
    return angle;
}

void ImuFusion_Init(void)
{
    gImuAngles.roll = 0.0f;
    gImuAngles.pitch = 0.0f;
    gImuAngles.yaw = 0.0f;
    gImuInitialized = false;
    ImuFusion_StartCalibration(IMU_FUSION_DEFAULT_CALIBRATION_SAMPLES);
}

void ImuFusion_StartCalibration(uint16_t requiredSamples)
{
    gGyroBiasX = 0.0f;
    gGyroBiasY = 0.0f;
    gGyroBiasZ = 0.0f;
    gGyroBiasSumX = 0.0f;
    gGyroBiasSumY = 0.0f;
    gGyroBiasSumZ = 0.0f;
    gCalibrationSamples = 0U;
    gCalibrationRequiredSamples = (requiredSamples == 0U) ?
        IMU_FUSION_DEFAULT_CALIBRATION_SAMPLES : requiredSamples;
    gCalibrated = false;
    gImuInitialized = false;
}

void ImuFusion_Update(const LSM6DSV16X_RawData_t *rawData, float deltaTimeSeconds)
{
    float accelX;
    float accelY;
    float accelZ;
    float accelRoll;
    float accelPitch;
    float gyroRoll;
    float gyroPitch;
    float gyroYaw;
    float accelerationMagnitude;
    bool stationary;

    if ((rawData == 0) || (deltaTimeSeconds <= 0.0f) ||
        (deltaTimeSeconds > 0.1f)) {
        return;
    }

    accelX = (float) rawData->accelX * IMU_FUSION_ACCEL_G_PER_LSB;
    accelY = (float) rawData->accelY * IMU_FUSION_ACCEL_G_PER_LSB;
    accelZ = (float) rawData->accelZ * IMU_FUSION_ACCEL_G_PER_LSB;
    accelRoll = atan2f(accelY, accelZ) * IMU_FUSION_RAD_TO_DEG;
    accelPitch = atan2f(-accelX, sqrtf(accelY * accelY + accelZ * accelZ)) *
                 IMU_FUSION_RAD_TO_DEG;

    gyroRoll = (float) rawData->gyroX * IMU_FUSION_GYRO_DPS_PER_LSB;
    gyroPitch = (float) rawData->gyroY * IMU_FUSION_GYRO_DPS_PER_LSB;
    gyroYaw = (float) rawData->gyroZ * IMU_FUSION_GYRO_DPS_PER_LSB;
    accelerationMagnitude = sqrtf(accelX * accelX + accelY * accelY + accelZ * accelZ);
    stationary = (fabsf(gyroRoll) < IMU_FUSION_STATIONARY_GYRO_DPS) &&
        (fabsf(gyroPitch) < IMU_FUSION_STATIONARY_GYRO_DPS) &&
        (fabsf(gyroYaw) < IMU_FUSION_STATIONARY_GYRO_DPS) &&
        (accelerationMagnitude > IMU_FUSION_STATIONARY_ACCEL_MIN_G) &&
        (accelerationMagnitude < IMU_FUSION_STATIONARY_ACCEL_MAX_G);

    if (!gCalibrated) {
        if (stationary) {
            gGyroBiasSumX += gyroRoll;
            gGyroBiasSumY += gyroPitch;
            gGyroBiasSumZ += gyroYaw;
            gCalibrationSamples++;
        }
        if (gCalibrationSamples >= gCalibrationRequiredSamples) {
            gGyroBiasX = gGyroBiasSumX / (float) gCalibrationSamples;
            gGyroBiasY = gGyroBiasSumY / (float) gCalibrationSamples;
            gGyroBiasZ = gGyroBiasSumZ / (float) gCalibrationSamples;
            gCalibrated = true;
            gImuInitialized = false;
        }
        return;
    }

    if (stationary) {
        gGyroBiasX += IMU_FUSION_BIAS_TRACKING_GAIN * (gyroRoll - gGyroBiasX);
        gGyroBiasY += IMU_FUSION_BIAS_TRACKING_GAIN * (gyroPitch - gGyroBiasY);
        gGyroBiasZ += IMU_FUSION_BIAS_TRACKING_GAIN * (gyroYaw - gGyroBiasZ);
    }

    gyroRoll -= gGyroBiasX;
    gyroPitch -= gGyroBiasY;
    gyroYaw -= gGyroBiasZ;

    if (!gImuInitialized) {
        gImuAngles.roll = accelRoll;
        gImuAngles.pitch = accelPitch;
        gImuAngles.yaw = 0.0f;
        gImuInitialized = true;
        return;
    }

    gImuAngles.roll = IMU_FUSION_COMPLEMENTARY_GAIN *
        (gImuAngles.roll + gyroRoll * deltaTimeSeconds) +
        (1.0f - IMU_FUSION_COMPLEMENTARY_GAIN) * accelRoll;
    gImuAngles.pitch = IMU_FUSION_COMPLEMENTARY_GAIN *
        (gImuAngles.pitch + gyroPitch * deltaTimeSeconds) +
        (1.0f - IMU_FUSION_COMPLEMENTARY_GAIN) * accelPitch;
    gImuAngles.yaw = ImuFusion_WrapAngle(gImuAngles.yaw +
        gyroYaw * deltaTimeSeconds);
}

void ImuFusion_GetAngles(ImuFusion_Angles_t *angles)
{
    if (angles != 0) {
        *angles = gImuAngles;
    }
}

uint16_t ImuFusion_GetCalibrationSampleCount(void)
{
    return gCalibrationSamples;
}

uint16_t ImuFusion_GetCalibrationRequiredSamples(void)
{
    return gCalibrationRequiredSamples;
}

uint8_t ImuFusion_IsCalibrated(void)
{
    return gCalibrated ? 1U : 0U;
}
