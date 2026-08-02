#include "GraySensor.h"

#include "Software/Delay.h"
#include "ti_msp_dl_config.h"

#define GRAY_SENSOR_MUX_SETTLE_US       (10U)
#define GRAY_SENSOR_ADC_TIMEOUT_LOOPS   (100000U)

static void GraySensor_SetAddress(uint8_t address)
{
    if ((address & 0x01U) != 0U) {
        DL_GPIO_setPins(GPIO_GRAY_GRAY_AD0_PORT, GPIO_GRAY_GRAY_AD0_PIN);
    } else {
        DL_GPIO_clearPins(GPIO_GRAY_GRAY_AD0_PORT, GPIO_GRAY_GRAY_AD0_PIN);
    }

    if ((address & 0x02U) != 0U) {
        DL_GPIO_setPins(GPIO_GRAY_GRAY_AD1_PORT, GPIO_GRAY_GRAY_AD1_PIN);
    } else {
        DL_GPIO_clearPins(GPIO_GRAY_GRAY_AD1_PORT, GPIO_GRAY_GRAY_AD1_PIN);
    }

    if ((address & 0x04U) != 0U) {
        DL_GPIO_setPins(GPIO_GRAY_GRAY_AD2_PORT, GPIO_GRAY_GRAY_AD2_PIN);
    } else {
        DL_GPIO_clearPins(GPIO_GRAY_GRAY_AD2_PORT, GPIO_GRAY_GRAY_AD2_PIN);
    }
}

static GraySensor_Status_t GraySensor_ReadAdc(uint16_t *value)
{
    uint32_t timeout = GRAY_SENSOR_ADC_TIMEOUT_LOOPS;

    DL_ADC12_clearInterruptStatus(
        ADC12_GRAY_INST, DL_ADC12_INTERRUPT_MEM0_RESULT_LOADED);
    DL_ADC12_startConversion(ADC12_GRAY_INST);

    while (DL_ADC12_getRawInterruptStatus(
               ADC12_GRAY_INST,
               DL_ADC12_INTERRUPT_MEM0_RESULT_LOADED) == 0U) {
        if (timeout-- == 0U) {
            return GRAY_SENSOR_ERROR_ADC_TIMEOUT;
        }
    }

    *value = DL_ADC12_getMemResult(ADC12_GRAY_INST, ADC12_GRAY_ADCMEM_0);
    /* The ADC requires ENC to be asserted again before the next software trigger. */
    DL_ADC12_enableConversions(ADC12_GRAY_INST);
    return GRAY_SENSOR_OK;
}

void GraySensor_Init(void)
{
    GraySensor_SetAddress(0U);
    GraySensor_Enable(true);
    Delay_us(GRAY_SENSOR_MUX_SETTLE_US);
}

void GraySensor_Enable(bool enable)
{
    if (enable) {
        /* The module EN input is active low. */
        DL_GPIO_clearPins(GPIO_GRAY_GRAY_EN_PORT, GPIO_GRAY_GRAY_EN_PIN);
    } else {
        DL_GPIO_setPins(GPIO_GRAY_GRAY_EN_PORT, GPIO_GRAY_GRAY_EN_PIN);
    }
}

GraySensor_Status_t GraySensor_SelectChannel(GraySensor_Channel_t channel)
{
    if ((uint32_t) channel >= GRAY_SENSOR_CHANNEL_COUNT) {
        return GRAY_SENSOR_ERROR_ARGUMENT;
    }

    GraySensor_SetAddress((uint8_t) channel);
    Delay_us(GRAY_SENSOR_MUX_SETTLE_US);
    return GRAY_SENSOR_OK;
}

GraySensor_Status_t GraySensor_ReadChannel(GraySensor_Channel_t channel,
                                            uint16_t *value)
{
    GraySensor_Status_t status;

    if (value == 0) {
        return GRAY_SENSOR_ERROR_ARGUMENT;
    }

    status = GraySensor_SelectChannel(channel);
    if (status != GRAY_SENSOR_OK) {
        return status;
    }

    return GraySensor_ReadAdc(value);
}

GraySensor_Status_t GraySensor_ReadAll(uint16_t values[GRAY_SENSOR_CHANNEL_COUNT])
{
    GraySensor_Status_t status;
    uint8_t index;

    if (values == 0) {
        return GRAY_SENSOR_ERROR_ARGUMENT;
    }

    for (index = 0U; index < GRAY_SENSOR_CHANNEL_COUNT; index++) {
        status = GraySensor_ReadChannel((GraySensor_Channel_t) index,
                                        &values[index]);
        if (status != GRAY_SENSOR_OK) {
            return status;
        }
    }

    return GRAY_SENSOR_OK;
}

bool GraySensor_GetErrorPinLevel(void)
{
    return DL_GPIO_readPins(GPIO_GRAY_GRAY_ERR_PORT,
                            GPIO_GRAY_GRAY_ERR_PIN) != 0U;
}
