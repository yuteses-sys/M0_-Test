/*
 * Copyright (c) 2023, Texas Instruments Incorporated - http://www.ti.com
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/*
 *  ============ ti_msp_dl_config.h =============
 *  Configured MSPM0 DriverLib module declarations
 *
 *  DO NOT EDIT - This file is generated for the MSPM0G350X
 *  by the SysConfig tool.
 */
#ifndef ti_msp_dl_config_h
#define ti_msp_dl_config_h

#define CONFIG_MSPM0G350X
#define CONFIG_MSPM0G3507

#if defined(__ti_version__) || defined(__TI_COMPILER_VERSION__)
#define SYSCONFIG_WEAK __attribute__((weak))
#elif defined(__IAR_SYSTEMS_ICC__)
#define SYSCONFIG_WEAK __weak
#elif defined(__GNUC__)
#define SYSCONFIG_WEAK __attribute__((weak))
#endif

#include <ti/devices/msp/msp.h>
#include <ti/driverlib/driverlib.h>
#include <ti/driverlib/m0p/dl_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 *  ======== SYSCFG_DL_init ========
 *  Perform all required MSP DL initialization
 *
 *  This function should be called once at a point before any use of
 *  MSP DL.
 */


/* clang-format off */

#define POWER_STARTUP_DELAY                                                (16)


#define CPUCLK_FREQ                                                     32000000



/* Defines for MOTOR_PWM */
#define MOTOR_PWM_INST                                                     TIMA0
#define MOTOR_PWM_INST_IRQHandler                               TIMA0_IRQHandler
#define MOTOR_PWM_INST_INT_IRQN                                 (TIMA0_INT_IRQn)
#define MOTOR_PWM_INST_CLK_FREQ                                         32000000
/* GPIO defines for channel 0 */
#define GPIO_MOTOR_PWM_C0_PORT                                             GPIOA
#define GPIO_MOTOR_PWM_C0_PIN                                      DL_GPIO_PIN_8
#define GPIO_MOTOR_PWM_C0_IOMUX                                  (IOMUX_PINCM19)
#define GPIO_MOTOR_PWM_C0_IOMUX_FUNC                 IOMUX_PINCM19_PF_TIMA0_CCP0
#define GPIO_MOTOR_PWM_C0_IDX                                DL_TIMER_CC_0_INDEX
/* GPIO defines for channel 1 */
#define GPIO_MOTOR_PWM_C1_PORT                                             GPIOA
#define GPIO_MOTOR_PWM_C1_PIN                                      DL_GPIO_PIN_9
#define GPIO_MOTOR_PWM_C1_IOMUX                                  (IOMUX_PINCM20)
#define GPIO_MOTOR_PWM_C1_IOMUX_FUNC                 IOMUX_PINCM20_PF_TIMA0_CCP1
#define GPIO_MOTOR_PWM_C1_IDX                                DL_TIMER_CC_1_INDEX




/* Defines for OLED */
#define OLED_INST                                                           I2C0
#define OLED_INST_IRQHandler                                     I2C0_IRQHandler
#define OLED_INST_INT_IRQN                                         I2C0_INT_IRQn
#define OLED_BUS_SPEED_HZ                                                 400000
#define GPIO_OLED_SDA_PORT                                                 GPIOA
#define GPIO_OLED_SDA_PIN                                          DL_GPIO_PIN_0
#define GPIO_OLED_IOMUX_SDA                                       (IOMUX_PINCM1)
#define GPIO_OLED_IOMUX_SDA_FUNC                        IOMUX_PINCM1_PF_I2C0_SDA
#define GPIO_OLED_SCL_PORT                                                 GPIOA
#define GPIO_OLED_SCL_PIN                                          DL_GPIO_PIN_1
#define GPIO_OLED_IOMUX_SCL                                       (IOMUX_PINCM2)
#define GPIO_OLED_IOMUX_SCL_FUNC                        IOMUX_PINCM2_PF_I2C0_SCL


/* Defines for UART_ZIGBEE */
#define UART_ZIGBEE_INST                                                   UART3
#define UART_ZIGBEE_INST_FREQUENCY                                      32000000
#define UART_ZIGBEE_INST_IRQHandler                             UART3_IRQHandler
#define UART_ZIGBEE_INST_INT_IRQN                                 UART3_INT_IRQn
#define GPIO_UART_ZIGBEE_RX_PORT                                           GPIOB
#define GPIO_UART_ZIGBEE_TX_PORT                                           GPIOB
#define GPIO_UART_ZIGBEE_RX_PIN                                    DL_GPIO_PIN_3
#define GPIO_UART_ZIGBEE_TX_PIN                                    DL_GPIO_PIN_2
#define GPIO_UART_ZIGBEE_IOMUX_RX                                (IOMUX_PINCM16)
#define GPIO_UART_ZIGBEE_IOMUX_TX                                (IOMUX_PINCM15)
#define GPIO_UART_ZIGBEE_IOMUX_RX_FUNC                 IOMUX_PINCM16_PF_UART3_RX
#define GPIO_UART_ZIGBEE_IOMUX_TX_FUNC                 IOMUX_PINCM15_PF_UART3_TX
#define UART_ZIGBEE_BAUD_RATE                                           (115200)
#define UART_ZIGBEE_IBRD_32_MHZ_115200_BAUD                                 (17)
#define UART_ZIGBEE_FBRD_32_MHZ_115200_BAUD                                 (23)
/* Defines for UART_DEBUG */
#define UART_DEBUG_INST                                                    UART1
#define UART_DEBUG_INST_FREQUENCY                                       32000000
#define UART_DEBUG_INST_IRQHandler                              UART1_IRQHandler
#define UART_DEBUG_INST_INT_IRQN                                  UART1_INT_IRQn
#define GPIO_UART_DEBUG_RX_PORT                                            GPIOB
#define GPIO_UART_DEBUG_TX_PORT                                            GPIOB
#define GPIO_UART_DEBUG_RX_PIN                                     DL_GPIO_PIN_5
#define GPIO_UART_DEBUG_TX_PIN                                     DL_GPIO_PIN_4
#define GPIO_UART_DEBUG_IOMUX_RX                                 (IOMUX_PINCM18)
#define GPIO_UART_DEBUG_IOMUX_TX                                 (IOMUX_PINCM17)
#define GPIO_UART_DEBUG_IOMUX_RX_FUNC                  IOMUX_PINCM18_PF_UART1_RX
#define GPIO_UART_DEBUG_IOMUX_TX_FUNC                  IOMUX_PINCM17_PF_UART1_TX
#define UART_DEBUG_BAUD_RATE                                            (115200)
#define UART_DEBUG_IBRD_32_MHZ_115200_BAUD                                  (17)
#define UART_DEBUG_FBRD_32_MHZ_115200_BAUD                                  (23)




/* Defines for LSM_SPI */
#define LSM_SPI_INST                                                       SPI1
#define LSM_SPI_INST_IRQHandler                                 SPI1_IRQHandler
#define LSM_SPI_INST_INT_IRQN                                     SPI1_INT_IRQn
#define GPIO_LSM_SPI_PICO_PORT                                            GPIOB
#define GPIO_LSM_SPI_PICO_PIN                                     DL_GPIO_PIN_8
#define GPIO_LSM_SPI_IOMUX_PICO                                 (IOMUX_PINCM25)
#define GPIO_LSM_SPI_IOMUX_PICO_FUNC                 IOMUX_PINCM25_PF_SPI1_PICO
#define GPIO_LSM_SPI_POCI_PORT                                            GPIOB
#define GPIO_LSM_SPI_POCI_PIN                                     DL_GPIO_PIN_7
#define GPIO_LSM_SPI_IOMUX_POCI                                 (IOMUX_PINCM24)
#define GPIO_LSM_SPI_IOMUX_POCI_FUNC                 IOMUX_PINCM24_PF_SPI1_POCI
/* GPIO configuration for LSM_SPI */
#define GPIO_LSM_SPI_SCLK_PORT                                            GPIOB
#define GPIO_LSM_SPI_SCLK_PIN                                     DL_GPIO_PIN_9
#define GPIO_LSM_SPI_IOMUX_SCLK                                 (IOMUX_PINCM26)
#define GPIO_LSM_SPI_IOMUX_SCLK_FUNC                 IOMUX_PINCM26_PF_SPI1_SCLK



/* Defines for ADC12_GRAY */
#define ADC12_GRAY_INST                                                     ADC0
#define ADC12_GRAY_INST_IRQHandler                               ADC0_IRQHandler
#define ADC12_GRAY_INST_INT_IRQN                                 (ADC0_INT_IRQn)
#define ADC12_GRAY_ADCMEM_0                                   DL_ADC12_MEM_IDX_0
#define ADC12_GRAY_ADCMEM_0_REF                  DL_ADC12_REFERENCE_VOLTAGE_VDDA
#define ADC12_GRAY_ADCMEM_0_REF_VOLTAGE_V                                     3.3
#define GPIO_ADC12_GRAY_C6_PORT                                            GPIOB
#define GPIO_ADC12_GRAY_C6_PIN                                    DL_GPIO_PIN_20
#define GPIO_ADC12_GRAY_IOMUX_C6                                 (IOMUX_PINCM48)
#define GPIO_ADC12_GRAY_IOMUX_C6_FUNC             (IOMUX_PINCM48_PF_UNCONNECTED)



/* Port definition for Pin Group LED1 */
#define LED1_PORT                                                        (GPIOA)

/* Defines for M0_LED0: GPIOA.17 with pinCMx 39 on package pin 10 */
#define LED1_M0_LED0_PIN                                        (DL_GPIO_PIN_17)
#define LED1_M0_LED0_IOMUX                                       (IOMUX_PINCM39)
/* Port definition for Pin Group LED2 */
#define LED2_PORT                                                        (GPIOB)

/* Defines for M0_LED1: GPIOB.19 with pinCMx 45 on package pin 16 */
#define LED2_M0_LED1_PIN                                        (DL_GPIO_PIN_19)
#define LED2_M0_LED1_IOMUX                                       (IOMUX_PINCM45)
/* Port definition for Pin Group LSM_CS0 */
#define LSM_CS0_PORT                                                     (GPIOB)

/* Defines for LSM_CS: GPIOB.25 with pinCMx 56 on package pin 27 */
#define LSM_CS0_LSM_CS_PIN                                      (DL_GPIO_PIN_25)
#define LSM_CS0_LSM_CS_IOMUX                                     (IOMUX_PINCM56)
/* Port definition for Pin Group FLASH_CS */
#define FLASH_CS_PORT                                                    (GPIOB)

/* Defines for FLASH_CS_1: GPIOB.6 with pinCMx 23 on package pin 58 */
#define FLASH_CS_FLASH_CS_1_PIN                                  (DL_GPIO_PIN_6)
#define FLASH_CS_FLASH_CS_1_IOMUX                                (IOMUX_PINCM23)
/* Port definition for Pin Group LSM_INT */
#define LSM_INT_PORT                                                     (GPIOA)

/* Defines for LSM_INT_1: GPIOA.2 with pinCMx 7 on package pin 42 */
#define LSM_INT_LSM_INT_1_PIN                                    (DL_GPIO_PIN_2)
#define LSM_INT_LSM_INT_1_IOMUX                                   (IOMUX_PINCM7)
/* Port definition for Pin Group Buzzer */
#define Buzzer_PORT                                                      (GPIOA)

/* Defines for Buzzer_1: GPIOA.30 with pinCMx 5 on package pin 37 */
#define Buzzer_Buzzer_1_PIN                                     (DL_GPIO_PIN_30)
#define Buzzer_Buzzer_1_IOMUX                                     (IOMUX_PINCM5)
/* Port definition for Pin Group KEY1 */
#define KEY1_PORT                                                        (GPIOB)

/* Defines for PIN_0: GPIOB.26 with pinCMx 57 on package pin 28 */
#define KEY1_PIN_0_PIN                                          (DL_GPIO_PIN_26)
#define KEY1_PIN_0_IOMUX                                         (IOMUX_PINCM57)
/* Port definition for Pin Group KEY2 */
#define KEY2_PORT                                                        (GPIOB)

/* Defines for PIN_1: GPIOB.27 with pinCMx 58 on package pin 29 */
#define KEY2_PIN_1_PIN                                          (DL_GPIO_PIN_27)
#define KEY2_PIN_1_IOMUX                                         (IOMUX_PINCM58)
/* Port definition for Pin Group KEY3 */
#define KEY3_PORT                                                        (GPIOA)

/* Defines for PIN_2: GPIOA.28 with pinCMx 3 on package pin 35 */
#define KEY3_PIN_2_PIN                                          (DL_GPIO_PIN_28)
#define KEY3_PIN_2_IOMUX                                          (IOMUX_PINCM3)
/* Port definition for Pin Group KEY4 */
#define KEY4_PORT                                                        (GPIOA)

/* Defines for PIN_3: GPIOA.25 with pinCMx 55 on package pin 26 */
#define KEY4_PIN_3_PIN                                          (DL_GPIO_PIN_25)
#define KEY4_PIN_3_IOMUX                                         (IOMUX_PINCM55)
/* Port definition for Pin Group GPIO_CITIE */
#define GPIO_CITIE_PORT                                                  (GPIOA)

/* Defines for GPIO_CITIE1: GPIOA.13 with pinCMx 35 on package pin 6 */
#define GPIO_CITIE_GPIO_CITIE1_PIN                              (DL_GPIO_PIN_13)
#define GPIO_CITIE_GPIO_CITIE1_IOMUX                             (IOMUX_PINCM35)
/* Defines for GRAY_EN: GPIOB.0 with pinCMx 12 on package pin 47 */
#define GPIO_GRAY_GRAY_EN_PORT                                           (GPIOB)
#define GPIO_GRAY_GRAY_EN_PIN                                    (DL_GPIO_PIN_0)
#define GPIO_GRAY_GRAY_EN_IOMUX                                  (IOMUX_PINCM12)
/* Defines for GRAY_AD2: GPIOA.16 with pinCMx 38 on package pin 9 */
#define GPIO_GRAY_GRAY_AD2_PORT                                          (GPIOA)
#define GPIO_GRAY_GRAY_AD2_PIN                                  (DL_GPIO_PIN_16)
#define GPIO_GRAY_GRAY_AD2_IOMUX                                 (IOMUX_PINCM38)
/* Defines for GRAY_AD1: GPIOA.24 with pinCMx 54 on package pin 25 */
#define GPIO_GRAY_GRAY_AD1_PORT                                          (GPIOA)
#define GPIO_GRAY_GRAY_AD1_PIN                                  (DL_GPIO_PIN_24)
#define GPIO_GRAY_GRAY_AD1_IOMUX                                 (IOMUX_PINCM54)
/* Defines for GRAY_AD0: GPIOA.15 with pinCMx 37 on package pin 8 */
#define GPIO_GRAY_GRAY_AD0_PORT                                          (GPIOA)
#define GPIO_GRAY_GRAY_AD0_PIN                                  (DL_GPIO_PIN_15)
#define GPIO_GRAY_GRAY_AD0_IOMUX                                 (IOMUX_PINCM37)
/* Defines for GRAY_ERR: GPIOB.23 with pinCMx 51 on package pin 22 */
#define GPIO_GRAY_GRAY_ERR_PORT                                          (GPIOB)
#define GPIO_GRAY_GRAY_ERR_PIN                                  (DL_GPIO_PIN_23)
#define GPIO_GRAY_GRAY_ERR_IOMUX                                 (IOMUX_PINCM51)
/* Port definition for Pin Group GPIO_MOTOR */
#define GPIO_MOTOR_PORT                                                  (GPIOB)

/* Defines for MOTOR_AIN1: GPIOB.12 with pinCMx 29 on package pin 64 */
#define GPIO_MOTOR_MOTOR_AIN1_PIN                               (DL_GPIO_PIN_12)
#define GPIO_MOTOR_MOTOR_AIN1_IOMUX                              (IOMUX_PINCM29)
/* Defines for MOTOR_AIN2: GPIOB.13 with pinCMx 30 on package pin 1 */
#define GPIO_MOTOR_MOTOR_AIN2_PIN                               (DL_GPIO_PIN_13)
#define GPIO_MOTOR_MOTOR_AIN2_IOMUX                              (IOMUX_PINCM30)
/* Defines for MOTOR_BIN1: GPIOB.14 with pinCMx 31 on package pin 2 */
#define GPIO_MOTOR_MOTOR_BIN1_PIN                               (DL_GPIO_PIN_14)
#define GPIO_MOTOR_MOTOR_BIN1_IOMUX                              (IOMUX_PINCM31)
/* Defines for MOTOR_BIN2: GPIOB.15 with pinCMx 32 on package pin 3 */
#define GPIO_MOTOR_MOTOR_BIN2_PIN                               (DL_GPIO_PIN_15)
#define GPIO_MOTOR_MOTOR_BIN2_IOMUX                              (IOMUX_PINCM32)
/* Defines for ENCODER_A_A: GPIOA.26 with pinCMx 59 on package pin 30 */
#define GPIO_ENCODER_ENCODER_A_A_PORT                                    (GPIOA)
// pins affected by this interrupt request:["ENCODER_A_A"]
#define GPIO_ENCODER_GPIOA_INT_IRQN                             (GPIOA_INT_IRQn)
#define GPIO_ENCODER_GPIOA_INT_IIDX             (DL_INTERRUPT_GROUP1_IIDX_GPIOA)
#define GPIO_ENCODER_ENCODER_A_A_IIDX                       (DL_GPIO_IIDX_DIO26)
#define GPIO_ENCODER_ENCODER_A_A_PIN                            (DL_GPIO_PIN_26)
#define GPIO_ENCODER_ENCODER_A_A_IOMUX                           (IOMUX_PINCM59)
/* Defines for ENCODER_A_B: GPIOA.27 with pinCMx 60 on package pin 31 */
#define GPIO_ENCODER_ENCODER_A_B_PORT                                    (GPIOA)
#define GPIO_ENCODER_ENCODER_A_B_PIN                            (DL_GPIO_PIN_27)
#define GPIO_ENCODER_ENCODER_A_B_IOMUX                           (IOMUX_PINCM60)
/* Defines for ENCODER_B_A: GPIOB.10 with pinCMx 27 on package pin 62 */
#define GPIO_ENCODER_ENCODER_B_A_PORT                                    (GPIOB)
// pins affected by this interrupt request:["ENCODER_B_A"]
#define GPIO_ENCODER_GPIOB_INT_IRQN                             (GPIOB_INT_IRQn)
#define GPIO_ENCODER_GPIOB_INT_IIDX             (DL_INTERRUPT_GROUP1_IIDX_GPIOB)
#define GPIO_ENCODER_ENCODER_B_A_IIDX                       (DL_GPIO_IIDX_DIO10)
#define GPIO_ENCODER_ENCODER_B_A_PIN                            (DL_GPIO_PIN_10)
#define GPIO_ENCODER_ENCODER_B_A_IOMUX                           (IOMUX_PINCM27)
/* Defines for ENCODER_B_B: GPIOB.11 with pinCMx 28 on package pin 63 */
#define GPIO_ENCODER_ENCODER_B_B_PORT                                    (GPIOB)
#define GPIO_ENCODER_ENCODER_B_B_PIN                            (DL_GPIO_PIN_11)
#define GPIO_ENCODER_ENCODER_B_B_IOMUX                           (IOMUX_PINCM28)


/* clang-format on */

void SYSCFG_DL_init(void);
void SYSCFG_DL_initPower(void);
void SYSCFG_DL_GPIO_init(void);
void SYSCFG_DL_SYSCTL_init(void);
void SYSCFG_DL_MOTOR_PWM_init(void);
void SYSCFG_DL_OLED_init(void);
void SYSCFG_DL_UART_ZIGBEE_init(void);
void SYSCFG_DL_UART_DEBUG_init(void);
void SYSCFG_DL_LSM_SPI_init(void);
void SYSCFG_DL_ADC12_GRAY_init(void);


bool SYSCFG_DL_saveConfiguration(void);
bool SYSCFG_DL_restoreConfiguration(void);

#ifdef __cplusplus
}
#endif

#endif /* ti_msp_dl_config_h */
