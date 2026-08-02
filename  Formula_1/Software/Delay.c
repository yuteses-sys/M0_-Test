#include "Delay.h"
#include "ti_msp_dl_config.h"

#define DELAY_CYCLES_PER_US   (CPUCLK_FREQ / 1000000U)
#define DELAY_CYCLES_PER_MS   (CPUCLK_FREQ / 1000U)

/*
 * DriverLib delay_cycles() requires a value of at least 3. This wrapper
 * prevents unsigned underflow for invalid short delays.
 */
static void Delay_Cycles(uint32_t cycles)
{
    if (cycles >= 3U) {
        delay_cycles(cycles);
    }
}

void Delay_us(uint32_t microseconds)
{
    while (microseconds-- > 0U) {
        Delay_Cycles(DELAY_CYCLES_PER_US);
    }
}

void Delay_ms(uint32_t milliseconds)
{
    while (milliseconds-- > 0U) {
        Delay_Cycles(DELAY_CYCLES_PER_MS);
    }
}
