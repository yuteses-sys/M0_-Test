#include "Uart.h"

#include <stdarg.h>
#include <stdio.h>

#include "ti_msp_dl_config.h"


static volatile uint8_t gUartZigbeeRxBuffer[UART_ZIGBEE_RX_BUFFER_SIZE];
static volatile uint16_t gUartZigbeeRxHead;
static volatile uint16_t gUartZigbeeRxTail;
static volatile uint32_t gUartZigbeeRxOverflowCount;

static uint16_t Uart_ZigbeeNextIndex(uint16_t index)
{
    index++;

    if (index >= UART_ZIGBEE_RX_BUFFER_SIZE) {
        index = 0U;
    }

    return index;
}

static uint32_t Uart_EnterCritical(void)
{
    uint32_t primask = __get_PRIMASK();

    __disable_irq();
    return primask;
}

static void Uart_ExitCritical(uint32_t primask)
{
    __set_PRIMASK(primask);
}

static void Uart_ZigbeeStoreReceivedByte(uint8_t data)
{
    uint16_t nextHead = Uart_ZigbeeNextIndex(gUartZigbeeRxHead);

    if (nextHead == gUartZigbeeRxTail) {
        gUartZigbeeRxOverflowCount++;
        return;
    }

    gUartZigbeeRxBuffer[gUartZigbeeRxHead] = data;
    gUartZigbeeRxHead = nextHead;
}

void Uart_Init(void)
{
    /* Prevent an RX interrupt from using the buffer while it is reset. */
    NVIC_DisableIRQ(UART_ZIGBEE_INST_INT_IRQN);

    gUartZigbeeRxHead = 0U;
    gUartZigbeeRxTail = 0U;
    gUartZigbeeRxOverflowCount = 0U;

    /* SysConfig also enables this source; keeping it here makes the driver
     * robust if the generated configuration is refreshed later. */
    DL_UART_Main_enableInterrupt(UART_ZIGBEE_INST,
                                 DL_UART_MAIN_INTERRUPT_RX);
    NVIC_ClearPendingIRQ(UART_ZIGBEE_INST_INT_IRQN);
    NVIC_EnableIRQ(UART_ZIGBEE_INST_INT_IRQN);
}

void Uart_DebugSendByte(uint8_t data)
{
    DL_UART_Main_transmitDataBlocking(UART_DEBUG_INST, data);
}

void Uart_DebugSendData(const uint8_t *data, uint16_t length)
{
    uint16_t index;

    if (data == 0) {
        return;
    }

    for (index = 0U; index < length; index++) {
        Uart_DebugSendByte(data[index]);
    }
}

void Uart_DebugSendString(const char *text)
{
    if (text == 0) {
        return;
    }

    while (*text != '\0') {
        Uart_DebugSendByte((uint8_t) *text);
        text++;
    }
}

void Uart_DebugSendLine(const char *text)
{
    Uart_DebugSendString(text);
    Uart_DebugSendString("\r\n");
}

void Uart_DebugPrintf(const char *format, ...)
{
    char buffer[UART_DEBUG_PRINTF_BUFFER_SIZE];
    va_list arguments;
    int length;

    if (format == 0) {
        return;
    }

    va_start(arguments, format);
    length = vsnprintf(buffer, sizeof(buffer), format, arguments);
    va_end(arguments);

    if (length <= 0) {
        return;
    }

    if ((uint32_t) length >= sizeof(buffer)) {
        Uart_DebugSendData((const uint8_t *) buffer,
                           (uint16_t) (sizeof(buffer) - 1U));
        return;
    }

    Uart_DebugSendData((const uint8_t *) buffer, (uint16_t) length);
}

void Uart_DebugSendUint32(uint32_t value)
{
    char digits[10];
    uint8_t count = 0U;

    do {
        digits[count] = (char) ('0' + (value % 10U));
        count++;
        value /= 10U;
    } while (value != 0U);

    while (count > 0U) {
        count--;
        Uart_DebugSendByte((uint8_t) digits[count]);
    }
}

void Uart_DebugSendInt32(int32_t value)
{
    uint32_t magnitude;

    if (value < 0) {
        Uart_DebugSendByte((uint8_t) '-');
        magnitude = (uint32_t) (-(value + 1));
        magnitude++;
    } else {
        magnitude = (uint32_t) value;
    }

    Uart_DebugSendUint32(magnitude);
}

void Uart_DebugSendHex8(uint8_t value)
{
    static const char hexDigits[] = "0123456789ABCDEF";

    Uart_DebugSendByte((uint8_t) hexDigits[(value >> 4U) & 0x0FU]);
    Uart_DebugSendByte((uint8_t) hexDigits[value & 0x0FU]);
}

void Uart_DebugSendHex16(uint16_t value)
{
    Uart_DebugSendHex8((uint8_t) (value >> 8U));
    Uart_DebugSendHex8((uint8_t) value);
}

void Uart_DebugSendHex32(uint32_t value)
{
    Uart_DebugSendHex16((uint16_t) (value >> 16U));
    Uart_DebugSendHex16((uint16_t) value);
}

void Uart_ZigbeeSendByte(uint8_t data)
{
    DL_UART_Main_transmitDataBlocking(UART_ZIGBEE_INST, data);
}

void Uart_ZigbeeSendData(const uint8_t *data, uint16_t length)
{
    uint16_t index;

    if (data == 0) {
        return;
    }

    for (index = 0U; index < length; index++) {
        Uart_ZigbeeSendByte(data[index]);
    }
}

void Uart_ZigbeeSendString(const char *text)
{
    if (text == 0) {
        return;
    }

    while (*text != '\0') {
        Uart_ZigbeeSendByte((uint8_t) *text);
        text++;
    }
}

bool Uart_ZigbeeReadByte(uint8_t *data)
{
    uint16_t tail;

    if (data == 0) {
        return false;
    }

    tail = gUartZigbeeRxTail;
    if (tail == gUartZigbeeRxHead) {
        return false;
    }

    *data = gUartZigbeeRxBuffer[tail];
    gUartZigbeeRxTail = Uart_ZigbeeNextIndex(tail);
    return true;
}

uint16_t Uart_ZigbeeAvailable(void)
{
    uint16_t head = gUartZigbeeRxHead;
    uint16_t tail = gUartZigbeeRxTail;

    if (head >= tail) {
        return head - tail;
    }

    return (uint16_t) (UART_ZIGBEE_RX_BUFFER_SIZE - tail + head);
}

uint32_t Uart_ZigbeeGetRxOverflowCount(void)
{
    uint32_t overflowCount;
    uint32_t primask = Uart_EnterCritical();

    overflowCount = gUartZigbeeRxOverflowCount;
    Uart_ExitCritical(primask);

    return overflowCount;
}

void Uart_ZigbeeClearRxBuffer(void)
{
    uint32_t primask = Uart_EnterCritical();

    gUartZigbeeRxTail = gUartZigbeeRxHead;
    Uart_ExitCritical(primask);
}

void UART_ZIGBEE_INST_IRQHandler(void)
{
    switch (DL_UART_Main_getPendingInterrupt(UART_ZIGBEE_INST)) {
        case DL_UART_MAIN_IIDX_RX:
            Uart_ZigbeeStoreReceivedByte(
                DL_UART_Main_receiveData(UART_ZIGBEE_INST));
            break;

        default:
            break;
    }
}
