#ifndef HARDWARE_UART_H
#define HARDWARE_UART_H

#include <stdbool.h>
#include <stdint.h>

/*
 * RX data is written by the UART3 interrupt and read by the main loop.
 * The usable capacity is one byte smaller than this value.
 */
#define UART_ZIGBEE_RX_BUFFER_SIZE    (256U)
#define UART_DEBUG_PRINTF_BUFFER_SIZE (128U)

/* Must be called once after SYSCFG_DL_init(). */
void Uart_Init(void);


// Uart_DebugSendLine("System ready");

// Uart_DebugPrintf("Yaw = %.2f\r\n", yaw);

// Uart_DebugSendUint32(123456U);

// Uart_DebugSendHex32(0x1234ABCDU);



/*
 * UART1 / PB4: blocking, send-only debug output to the USB-to-TTL adapter.
 * Do not call these functions from an interrupt service routine.
 */
void Uart_DebugSendByte(uint8_t data);
void Uart_DebugSendData(const uint8_t *data, uint16_t length);
void Uart_DebugSendString(const char *text);
void Uart_DebugSendLine(const char *text);
void Uart_DebugPrintf(const char *format, ...);
void Uart_DebugSendUint32(uint32_t value);
void Uart_DebugSendInt32(int32_t value);
void Uart_DebugSendHex8(uint8_t value);
void Uart_DebugSendHex16(uint16_t value);
void Uart_DebugSendHex32(uint32_t value);

/* UART3 / PB2-PB3: Zigbee transmit functions. */
void Uart_ZigbeeSendByte(uint8_t data);
void Uart_ZigbeeSendData(const uint8_t *data, uint16_t length);
void Uart_ZigbeeSendString(const char *text);

/* UART3 receive functions. Call these from the main loop, never from an ISR. */
bool Uart_ZigbeeReadByte(uint8_t *data);
uint16_t Uart_ZigbeeAvailable(void);
uint32_t Uart_ZigbeeGetRxOverflowCount(void);
void Uart_ZigbeeClearRxBuffer(void);

#endif /* HARDWARE_UART_H */
