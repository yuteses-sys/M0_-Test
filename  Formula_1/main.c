/*
 * Copyright (c) 2021, Texas Instruments Incorporated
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


// EncoderPid_Run(15);  /* 以共同目标 15 运行左右电机 */
// EncoderPid_Run(0);   /* 停止两个电机 */

#include "ti_msp_dl_config.h"
#include "Software/Delay.h"

#define ELECTROMAGNET_ON_TIME_MS  (1000U)
#define ELECTROMAGNET_OFF_TIME_MS (1000U)

int main(void)
{
    Delay_ms(100U);
    SYSCFG_DL_init();

    while (1)
    {
        /* PA13 输出高电平：MOS 管导通，电磁铁吸合。 */
        DL_GPIO_setPins(GPIO_CITIE_PORT, GPIO_CITIE_GPIO_CITIE1_PIN);
        Delay_ms(ELECTROMAGNET_ON_TIME_MS);

        /* PA13 输出低电平：MOS 管关断，电磁铁释放。 */
        DL_GPIO_clearPins(GPIO_CITIE_PORT, GPIO_CITIE_GPIO_CITIE1_PIN);
        Delay_ms(ELECTROMAGNET_OFF_TIME_MS);
    }
}
