#include "Lsm6dsv16x.h"
#include "Software/Delay.h"
#include "ti_msp_dl_config.h"

#include <stdbool.h>

#define LSM6DSV16X_SPI_READ_MASK       (0x80U)
#define LSM6DSV16X_SPI_TIMEOUT          (1000000UL)
#define LSM6DSV16X_RESET_TIMEOUT_MS     (10U)
#define LSM6DSV16X_ODR_120HZ             (0x06U)
#define LSM6DSV16X_GYRO_FS_500DPS        (0x02U)
#define LSM6DSV16X_ACCEL_FS_4G           (0x01U)

static int16_t LSM6DSV16X_MakeInt16(uint8_t lowByte, uint8_t highByte)
{
    return (int16_t) (((uint16_t) highByte << 8U) | lowByte);
}

static bool LSM6DSV16X_WaitForTxSpace(void)
{
    uint32_t timeout = LSM6DSV16X_SPI_TIMEOUT;

    while (DL_SPI_isTXFIFOFull(LSM_SPI_INST)) {
        if (timeout-- == 0U) {
            return false;
        }
    }
    return true;
}

static bool LSM6DSV16X_WaitForRxData(void)
{
    uint32_t timeout = LSM6DSV16X_SPI_TIMEOUT;

    while (DL_SPI_isRXFIFOEmpty(LSM_SPI_INST)) {
        if (timeout-- == 0U) {
            return false;
        }
    }
    return true;
}

static void LSM6DSV16X_FlushRxFifo(void)
{
    while (!DL_SPI_isRXFIFOEmpty(LSM_SPI_INST)) {
        (void) DL_SPI_receiveData8(LSM_SPI_INST);
    }
}

static bool LSM6DSV16X_TransferByte(uint8_t transmit, uint8_t *receive)
{
    if (!LSM6DSV16X_WaitForTxSpace()) {
        return false;
    }

    DL_SPI_transmitData8(LSM_SPI_INST, transmit);
    if (!LSM6DSV16X_WaitForRxData()) {
        return false;
    }

    if (receive != 0) {
        *receive = DL_SPI_receiveData8(LSM_SPI_INST);
    } else {
        (void) DL_SPI_receiveData8(LSM_SPI_INST);
    }
    return true;
}

static void LSM6DSV16X_Select(void)
{
    /* Keep the other device on the shared SPI bus deselected. */
    DL_GPIO_setPins(FLASH_CS_PORT, FLASH_CS_FLASH_CS_1_PIN);
    DL_GPIO_clearPins(LSM_CS0_PORT, LSM_CS0_LSM_CS_PIN);
    Delay_us(1U);
}

static void LSM6DSV16X_Deselect(void)
{
    uint32_t timeout = LSM6DSV16X_SPI_TIMEOUT;

    while (DL_SPI_isBusy(LSM_SPI_INST) && (timeout-- > 0U)) {
    }

    DL_GPIO_setPins(LSM_CS0_PORT, LSM_CS0_LSM_CS_PIN);
    Delay_us(1U);
}

uint8_t LSM6DSV16X_WriteReg(uint8_t reg, uint8_t data)
{
    bool success;

    LSM6DSV16X_FlushRxFifo();
    LSM6DSV16X_Select();
    success = LSM6DSV16X_TransferByte((uint8_t) (reg & 0x3FU), 0);
    if (success) {
        success = LSM6DSV16X_TransferByte(data, 0);
    }
    LSM6DSV16X_Deselect();

    return success ? LSM6DSV16X_OK : LSM6DSV16X_ERROR;
}

uint8_t LSM6DSV16X_ReadRegs(uint8_t reg, uint8_t *data, uint8_t length)
{
    bool success;
    uint8_t index;
    uint8_t command;

    if ((data == 0) || (length == 0U)) {
        return LSM6DSV16X_ERROR;
    }

    /*
     * LSM6DSV16X uses bit 7 as the read bit. Unlike older LSM6 devices,
     * bit 6 remains address bit AD6; automatic address increment is enabled
     * through CTRL3.IF_INC and must not be encoded in this command byte.
     */
    command = (uint8_t) (reg | LSM6DSV16X_SPI_READ_MASK);

    LSM6DSV16X_FlushRxFifo();
    LSM6DSV16X_Select();
    success = LSM6DSV16X_TransferByte(command, 0);
    for (index = 0U; success && (index < length); index++) {
        success = LSM6DSV16X_TransferByte(0x00U, &data[index]);
    }
    LSM6DSV16X_Deselect();

    return success ? LSM6DSV16X_OK : LSM6DSV16X_ERROR;
}

uint8_t LSM6DSV16X_ReadReg(uint8_t reg, uint8_t *data)
{
    return LSM6DSV16X_ReadRegs(reg, data, 1U);
}

uint8_t LSM6DSV16X_ReadWhoAmI(uint8_t *whoAmI)
{
    return LSM6DSV16X_ReadReg(LSM6DSV16X_WHO_AM_I_REG, whoAmI);
}

uint8_t LSM6DSV16X_ReadRawData(LSM6DSV16X_RawData_t *rawData)
{
    uint8_t data[12];

    if (rawData == 0) {
        return LSM6DSV16X_ERROR;
    }

    if (LSM6DSV16X_ReadRegs(LSM6DSV16X_OUTX_L_G_REG, data,
                            sizeof(data)) != LSM6DSV16X_OK) {
        return LSM6DSV16X_ERROR;
    }

    rawData->gyroX = LSM6DSV16X_MakeInt16(data[0], data[1]);
    rawData->gyroY = LSM6DSV16X_MakeInt16(data[2], data[3]);
    rawData->gyroZ = LSM6DSV16X_MakeInt16(data[4], data[5]);
    rawData->accelX = LSM6DSV16X_MakeInt16(data[6], data[7]);
    rawData->accelY = LSM6DSV16X_MakeInt16(data[8], data[9]);
    rawData->accelZ = LSM6DSV16X_MakeInt16(data[10], data[11]);

    return LSM6DSV16X_OK;
}

uint8_t LSM6DSV16X_Init(void)
{
    uint8_t whoAmI;
    uint8_t ctrl3;
    uint8_t retry;

    if (LSM6DSV16X_ReadWhoAmI(&whoAmI) != LSM6DSV16X_OK ||
        whoAmI != LSM6DSV16X_WHO_AM_I_VALUE) {
        return LSM6DSV16X_ERROR;
    }

    if (LSM6DSV16X_WriteReg(LSM6DSV16X_CTRL3_REG,
                             LSM6DSV16X_CTRL3_SW_RESET) != LSM6DSV16X_OK) {
        return LSM6DSV16X_ERROR;
    }

    for (retry = 0U; retry < LSM6DSV16X_RESET_TIMEOUT_MS; retry++) {
        Delay_ms(1U);
        if (LSM6DSV16X_ReadReg(LSM6DSV16X_CTRL3_REG, &ctrl3) != LSM6DSV16X_OK) {
            return LSM6DSV16X_ERROR;
        }
        if ((ctrl3 & LSM6DSV16X_CTRL3_SW_RESET) == 0U) {
            break;
        }
    }

    if (retry == LSM6DSV16X_RESET_TIMEOUT_MS) {
        return LSM6DSV16X_ERROR;
    }

    if (LSM6DSV16X_WriteReg(LSM6DSV16X_CTRL3_REG,
        LSM6DSV16X_CTRL3_BDU | LSM6DSV16X_CTRL3_IF_INC) != LSM6DSV16X_OK) {
        return LSM6DSV16X_ERROR;
    }
    if (LSM6DSV16X_WriteReg(LSM6DSV16X_CTRL6_REG,
        LSM6DSV16X_GYRO_FS_500DPS) != LSM6DSV16X_OK) {
        return LSM6DSV16X_ERROR;
    }
    if (LSM6DSV16X_WriteReg(LSM6DSV16X_CTRL1_REG,
        LSM6DSV16X_ODR_120HZ) != LSM6DSV16X_OK) {
        return LSM6DSV16X_ERROR;
    }
    if (LSM6DSV16X_WriteReg(LSM6DSV16X_CTRL8_REG,
        LSM6DSV16X_ACCEL_FS_4G) != LSM6DSV16X_OK) {
        return LSM6DSV16X_ERROR;
    }

    return LSM6DSV16X_WriteReg(LSM6DSV16X_CTRL2_REG,
        LSM6DSV16X_ODR_120HZ);
}
