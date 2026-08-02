#ifndef SOFTWARE_DELAY_H
#define SOFTWARE_DELAY_H

#include <stdint.h>

/* Blocking delays based on the configured CPU clock frequency. */
void Delay_us(uint32_t microseconds);
void Delay_ms(uint32_t milliseconds);

#endif /* SOFTWARE_DELAY_H */
