#ifndef HARDWARE_KEY_H
#define HARDWARE_KEY_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    KEY_1 = 0U,
    KEY_2,
    KEY_3,
    KEY_4
} Key_Id_t;

bool Key_IsPressed(Key_Id_t key);
bool Key_IsAnyPressed(void);

#endif /* HARDWARE_KEY_H */
