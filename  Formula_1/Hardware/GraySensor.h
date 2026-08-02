#ifndef HARDWARE_GRAY_SENSOR_H
#define HARDWARE_GRAY_SENSOR_H

#include <stdbool.h>
#include <stdint.h>

#define GRAY_SENSOR_CHANNEL_COUNT       (8U)
#define GRAY_SENSOR_ADC_MAX_VALUE       (4095U)

typedef enum {
    GRAY_SENSOR_CHANNEL_1 = 0U,
    GRAY_SENSOR_CHANNEL_2,
    GRAY_SENSOR_CHANNEL_3,
    GRAY_SENSOR_CHANNEL_4,
    GRAY_SENSOR_CHANNEL_5,
    GRAY_SENSOR_CHANNEL_6,
    GRAY_SENSOR_CHANNEL_7,
    GRAY_SENSOR_CHANNEL_8
} GraySensor_Channel_t;

typedef enum {
    GRAY_SENSOR_OK = 0U,
    GRAY_SENSOR_ERROR_ARGUMENT,
    GRAY_SENSOR_ERROR_ADC_TIMEOUT
} GraySensor_Status_t;

/* Must be called after SYSCFG_DL_init(). The sensor is enabled on return. */
void GraySensor_Init(void);

/* enable=true drives EN low; enable=false drives EN high and powers down the sensor. */
void GraySensor_Enable(bool enable);

/* Selects one of the eight CD4051 channels without starting an ADC conversion. */
GraySensor_Status_t GraySensor_SelectChannel(GraySensor_Channel_t channel);

/* Reads one channel. The returned value is a 12-bit ADC code in the range 0..4095. */
GraySensor_Status_t GraySensor_ReadChannel(GraySensor_Channel_t channel,
                                            uint16_t *value);

/* Reads all eight channels in physical order: probe 1 through probe 8. */
GraySensor_Status_t GraySensor_ReadAll(uint16_t values[GRAY_SENSOR_CHANNEL_COUNT]);

/* Returns the unprocessed logic level on ERR. Refer to the module fault indication. */
bool GraySensor_GetErrorPinLevel(void);

#endif /* HARDWARE_GRAY_SENSOR_H */
