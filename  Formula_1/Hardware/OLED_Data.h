#ifndef HARDWARE_OLED_DATA_H
#define HARDWARE_OLED_DATA_H

#include <stdint.h>

/* 16 x 16 点阵数据，按 SSD1306 页寻址格式存放。 */
extern const uint8_t OLED_Glyph_Ni[32];
extern const uint8_t OLED_Glyph_Hao[32];
extern const uint8_t OLED_Glyph_M[16];
extern const uint8_t OLED_Glyph_0[16];

/* Unsupported ASCII bytes use a visible '?' fallback glyph. */
const uint8_t *OLED_GetAsciiGlyph(char character);
const uint8_t *OLED_GetAsciiGlyph6x8(char character);

#endif /* HARDWARE_OLED_DATA_H */
