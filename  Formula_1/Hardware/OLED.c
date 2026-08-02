#include "OLED.h"
#include "OLED_Data.h"
#include "ti_msp_dl_config.h"

#include <stdbool.h>
#include <string.h>

#define OLED_I2C_ADDRESS       (0x3CU)
#define OLED_I2C_TIMEOUT       (1000000UL)
#define OLED_I2C_FIFO_SIZE     (8U)
#define OLED_DATA_CHUNK_SIZE   (OLED_I2C_FIFO_SIZE - 1U)

static uint8_t gOledDisplayBuffer[OLED_HEIGHT / 8U][OLED_WIDTH];

static bool OLED_WaitForIdle(void)
{
    uint32_t timeout = OLED_I2C_TIMEOUT;

    while ((DL_I2C_getControllerStatus(OLED_INST) &
            DL_I2C_CONTROLLER_STATUS_IDLE) == 0U) {
        if ((DL_I2C_getControllerStatus(OLED_INST) &
             DL_I2C_CONTROLLER_STATUS_ERROR) != 0U) {
            return false;
        }
        if (timeout-- == 0U) {
            return false;
        }
    }
    return true;
}

/*
 * DriverLib 的发送 FIFO 为 8 字节。SSD1306 的一帧数据按 7 个数据字节
 * 加一个控制字节分包发送，避免在轮询模式下发生 FIFO 溢出。
 */
static bool OLED_I2CWrite(const uint8_t *data, uint8_t length)
{
    uint32_t status;
    uint32_t timeout = OLED_I2C_TIMEOUT;

    if ((data == NULL) || (length == 0U) || (length > OLED_I2C_FIFO_SIZE)) {
        return false;
    }

    if (!OLED_WaitForIdle()) {
        return false;
    }

    if (DL_I2C_fillControllerTXFIFO(OLED_INST, data, length) != length) {
        return false;
    }

    DL_I2C_startControllerTransfer(OLED_INST, OLED_I2C_ADDRESS,
        DL_I2C_CONTROLLER_DIRECTION_TX, length);

    /* MSPM0 I2C_ERR_13：启动传输后至少等待 3 个 I2C 功能时钟周期。 */
    delay_cycles(3U);

    do {
        status = DL_I2C_getControllerStatus(OLED_INST);
        if (timeout-- == 0U) {
            return false;
        }
    } while ((status & DL_I2C_CONTROLLER_STATUS_BUSY) != 0U);

    return (status & DL_I2C_CONTROLLER_STATUS_ERROR) == 0U;
}

static bool OLED_WriteCommand(uint8_t command)
{
    const uint8_t transfer[2] = {0x00U, command};

    return OLED_I2CWrite(transfer, sizeof(transfer));
}

static bool OLED_WriteData(const uint8_t *data, uint8_t count)
{
    uint8_t transfer[OLED_I2C_FIFO_SIZE];
    uint8_t chunkSize;

    while (count > 0U) {
        chunkSize = (count > OLED_DATA_CHUNK_SIZE) ? OLED_DATA_CHUNK_SIZE : count;
        transfer[0] = 0x40U;
        (void) memcpy(&transfer[1], data, chunkSize);
        if (!OLED_I2CWrite(transfer, chunkSize + 1U)) {
            return false;
        }
        data += chunkSize;
        count -= chunkSize;
    }

    return true;
}

static bool OLED_SetCursor(uint8_t page, uint8_t x)
{
    if (!OLED_WriteCommand((uint8_t) (0xB0U | page))) {
        return false;
    }
    if (!OLED_WriteCommand((uint8_t) (0x10U | ((x & 0xF0U) >> 4U)))) {
        return false;
    }
    return OLED_WriteCommand((uint8_t) (x & 0x0FU));
}

void OLED_Init(void)
{
    const uint8_t initializationCommands[] = {
        0xAEU, 0x20U, 0x02U, 0xD5U, 0x80U, 0xA8U, 0x3FU, 0xD3U, 0x00U,
        0x40U, 0xA1U, 0xC8U, 0xDAU, 0x12U, 0x81U, 0xCFU,
        0xD9U, 0xF1U, 0xDBU, 0x30U, 0xA4U, 0xA6U, 0x8DU,
        0x14U, 0xAFU,
    };
    uint8_t index;

    for (index = 0U; index < sizeof(initializationCommands); index++) {
        if (!OLED_WriteCommand(initializationCommands[index])) {
            return;
        }
    }

    OLED_Clear();
    OLED_Update();
}

void OLED_Update(void)
{
    uint8_t page;

    for (page = 0U; page < (OLED_HEIGHT / 8U); page++) {
        if (!OLED_SetCursor(page, 0U) ||
            !OLED_WriteData(gOledDisplayBuffer[page], OLED_WIDTH)) {
            return;
        }
    }
}

void OLED_UpdateArea(int16_t x, int16_t y, uint8_t width, uint8_t height)
{
    int16_t firstPage;
    int16_t lastPage;
    int16_t page;
    int16_t xEnd;

    if ((width == 0U) || (height == 0U)) {
        return;
    }

    xEnd = x + (int16_t) width;
    if ((xEnd <= 0) || (x >= (int16_t) OLED_WIDTH) ||
        ((y + (int16_t) height) <= 0) || (y >= (int16_t) OLED_HEIGHT)) {
        return;
    }

    if (x < 0) {
        width = (uint8_t) (xEnd);
        x = 0;
    }
    if ((x + (int16_t) width) > (int16_t) OLED_WIDTH) {
        width = (uint8_t) ((int16_t) OLED_WIDTH - x);
    }

    firstPage = y / 8;
    lastPage = (y + (int16_t) height - 1) / 8;
    if (firstPage < 0) {
        firstPage = 0;
    }
    if (lastPage >= (int16_t) (OLED_HEIGHT / 8U)) {
        lastPage = (int16_t) (OLED_HEIGHT / 8U) - 1;
    }

    for (page = firstPage; page <= lastPage; page++) {
        if (!OLED_SetCursor((uint8_t) page, (uint8_t) x) ||
            !OLED_WriteData(&gOledDisplayBuffer[page][x], width)) {
            return;
        }
    }
}

void OLED_Clear(void)
{
    (void) memset(gOledDisplayBuffer, 0, sizeof(gOledDisplayBuffer));
}

void OLED_ClearArea(int16_t x, int16_t y, uint8_t width, uint8_t height)
{
    int16_t row;
    int16_t column;

    for (row = y; row < (y + (int16_t) height); row++) {
        for (column = x; column < (x + (int16_t) width); column++) {
            if ((column >= 0) && (column < (int16_t) OLED_WIDTH) &&
                (row >= 0) && (row < (int16_t) OLED_HEIGHT)) {
                gOledDisplayBuffer[row / 8][column] &=
                    (uint8_t) ~(1U << (row % 8));
            }
        }
    }
}

void OLED_DrawPoint(int16_t x, int16_t y)
{
    if ((x >= 0) && (x < (int16_t) OLED_WIDTH) &&
        (y >= 0) && (y < (int16_t) OLED_HEIGHT)) {
        gOledDisplayBuffer[y / 8][x] |= (uint8_t) (1U << (y % 8));
    }
}

uint8_t OLED_GetPoint(int16_t x, int16_t y)
{
    if ((x >= 0) && (x < (int16_t) OLED_WIDTH) &&
        (y >= 0) && (y < (int16_t) OLED_HEIGHT)) {
        return (uint8_t) ((gOledDisplayBuffer[y / 8][x] >> (y % 8)) & 0x01U);
    }
    return 0U;
}

void OLED_ShowImage(int16_t x, int16_t y, uint8_t width, uint8_t height,
                    const uint8_t *image)
{
    uint8_t page;
    uint8_t column;
    int16_t targetPage;
    int16_t shift;

    if ((image == NULL) || (width == 0U) || (height == 0U)) {
        return;
    }

    OLED_ClearArea(x, y, width, height);
    targetPage = y / 8;
    shift = y % 8;
    if (shift < 0) {
        shift += 8;
        targetPage--;
    }

    for (page = 0U; page < ((height + 7U) / 8U); page++) {
        for (column = 0U; column < width; column++) {
            const int16_t targetX = x + (int16_t) column;
            const uint8_t pixelData = image[(uint16_t) page * width + column];

            if ((targetX < 0) || (targetX >= (int16_t) OLED_WIDTH)) {
                continue;
            }
            if (((targetPage + page) >= 0) &&
                ((targetPage + page) < (int16_t) (OLED_HEIGHT / 8U))) {
                gOledDisplayBuffer[targetPage + page][targetX] |=
                    (uint8_t) (pixelData << shift);
            }
            if ((shift != 0) && ((targetPage + page + 1) >= 0) &&
                ((targetPage + page + 1) < (int16_t) (OLED_HEIGHT / 8U))) {
                gOledDisplayBuffer[targetPage + page + 1][targetX] |=
                    (uint8_t) (pixelData >> (8 - shift));
            }
        }
    }
}

void OLED_ShowChar(int16_t x, int16_t y, char character, uint8_t fontSize)
{
    const uint8_t *glyph;

    if (fontSize == OLED_8X16) {
        glyph = OLED_GetAsciiGlyph(character);
        if (glyph != NULL) {
            OLED_ShowImage(x, y, 8U, 16U, glyph);
        }
    } else if (fontSize == OLED_6X8) {
        glyph = OLED_GetAsciiGlyph6x8(character);
        if (glyph != NULL) {
            OLED_ShowImage(x, y, 6U, 8U, glyph);
        }
    }
}

void OLED_ShowString(int16_t x, int16_t y, const char *string,
                     uint8_t fontSize)
{
    const uint8_t *text = (const uint8_t *) string;
    int16_t offset = 0;

    if ((text == NULL) || ((fontSize != OLED_8X16) &&
                           (fontSize != OLED_6X8))) {
        return;
    }

    while (*text != 0U) {
        if ((fontSize == OLED_8X16) && (text[0] == 0xE4U) &&
            (text[1] == 0xBDU) && (text[2] == 0xA0U)) {
            OLED_ShowImage(x + offset, y, 16U, 16U, OLED_Glyph_Ni);
            text += 3;
            offset += 16;
        } else if ((fontSize == OLED_8X16) && (text[0] == 0xE5U) &&
                   (text[1] == 0xA5U) &&
                   (text[2] == 0xBDU)) {
            OLED_ShowImage(x + offset, y, 16U, 16U, OLED_Glyph_Hao);
            text += 3;
            offset += 16;
        } else {
            OLED_ShowChar(x + offset, y, (char) *text, fontSize);
            text++;
            offset += (int16_t) fontSize;
        }
    }
}
