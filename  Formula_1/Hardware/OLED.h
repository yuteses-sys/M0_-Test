#ifndef HARDWARE_OLED_H
#define HARDWARE_OLED_H

#include <stdint.h>

#define OLED_WIDTH          (128U)
#define OLED_HEIGHT         (64U)
#define OLED_8X16           (8U)
#define OLED_6X8            (6U)

/* 初始化 SSD1306，并清空软件显存。 */
void OLED_Init(void);

/* 将软件显存全部或指定区域刷新至 OLED。 */
void OLED_Update(void);
void OLED_UpdateArea(int16_t x, int16_t y, uint8_t width, uint8_t height);

/* 软件显存绘制接口。调用 OLED_Update 后才会显示在屏幕上。 */
void OLED_Clear(void);
void OLED_ClearArea(int16_t x, int16_t y, uint8_t width, uint8_t height);
void OLED_DrawPoint(int16_t x, int16_t y);
uint8_t OLED_GetPoint(int16_t x, int16_t y);
void OLED_ShowImage(int16_t x, int16_t y, uint8_t width, uint8_t height,
                    const uint8_t *image);
void OLED_ShowChar(int16_t x, int16_t y, char character, uint8_t fontSize);
void OLED_ShowString(int16_t x, int16_t y, const char *string,
                     uint8_t fontSize);

#endif /* HARDWARE_OLED_H */
