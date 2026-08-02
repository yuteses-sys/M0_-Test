#include "Key.h"
#include "ti_msp_dl_config.h"

bool Key_IsPressed(Key_Id_t key)
{
    switch (key) {
    case KEY_1:
        return DL_GPIO_readPins(KEY1_PORT, KEY1_PIN_0_PIN) == 0U;
    case KEY_2:
        return DL_GPIO_readPins(KEY2_PORT, KEY2_PIN_1_PIN) == 0U;
    case KEY_3:
        return DL_GPIO_readPins(KEY3_PORT, KEY3_PIN_2_PIN) == 0U;
    case KEY_4:
        return DL_GPIO_readPins(KEY4_PORT, KEY4_PIN_3_PIN) == 0U;
    default:
        return false;
    }
}

bool Key_IsAnyPressed(void)
{
    return Key_IsPressed(KEY_1) || Key_IsPressed(KEY_2) ||
        Key_IsPressed(KEY_3) || Key_IsPressed(KEY_4);
}
