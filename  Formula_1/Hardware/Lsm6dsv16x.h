#ifndef HARDWARE_LSM6DSV16X_H
#define HARDWARE_LSM6DSV16X_H

#include <stdint.h>

#define LSM6DSV16X_OK               (0U)
#define LSM6DSV16X_ERROR            (1U)

#define LSM6DSV16X_WHO_AM_I_REG     (0x0FU)
#define LSM6DSV16X_WHO_AM_I_VALUE   (0x70U)
#define LSM6DSV16X_CTRL1_REG         (0x10U)
#define LSM6DSV16X_CTRL2_REG         (0x11U)
#define LSM6DSV16X_CTRL3_REG        (0x12U)
#define LSM6DSV16X_CTRL6_REG         (0x15U)
#define LSM6DSV16X_CTRL8_REG         (0x17U)
#define LSM6DSV16X_CTRL3_SW_RESET   (0x01U)
#define LSM6DSV16X_CTRL3_IF_INC     (0x04U)
#define LSM6DSV16X_CTRL3_BDU        (0x40U)
#define LSM6DSV16X_OUTX_L_G_REG      (0x22U)

typedef struct {
    int16_t gyroX;
    int16_t gyroY;
    int16_t gyroZ;
    int16_t accelX;
    int16_t accelY;
    int16_t accelZ;
} LSM6DSV16X_RawData_t;

/* Initializes the software state and verifies the device identity. */
uint8_t LSM6DSV16X_Init(void);

/* SPI register access functions. Multi-byte reads use auto-increment. */
uint8_t LSM6DSV16X_WriteReg(uint8_t reg, uint8_t data);
uint8_t LSM6DSV16X_ReadReg(uint8_t reg, uint8_t *data);
uint8_t LSM6DSV16X_ReadRegs(uint8_t reg, uint8_t *data, uint8_t length);
uint8_t LSM6DSV16X_ReadRawData(LSM6DSV16X_RawData_t *rawData);

/* Reads register 0x0F without changing any sensor configuration. */
uint8_t LSM6DSV16X_ReadWhoAmI(uint8_t *whoAmI);

#endif /* HARDWARE_LSM6DSV16X_H */
