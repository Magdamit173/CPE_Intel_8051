/*
 * blink_led.c
 * ------------------------------------------------------------
 * Simple "ripple" LED example for the CPE Intel 8051 board
 * MCU   : AT89S52 (8051 core, 11.0592 MHz crystal)
 * Compiler: SDCC (Small Device C Compiler)
 *
 * Wiring:
 *   Connect 8 LEDs (with current-limiting resistors) to Port 1
 *   (P1.0 - P1.7), e.g. via the PORT 1 header (J1).
 *
 * Build:
 *   sdcc -mmcs51 --model-small blink_led.c
 *   packihx blink_led.ihx > blink_led.hex
 *
 * Flash (via Arduino-as-ISP or a dedicated AT89S programmer):
 *   avrdude -c stk500v1 -p at89s52 -P COM3 -b 19200 -U flash:w:blink_led.hex:i
 *   (replace COM3 / -c / -b with whatever matches your programmer)
 * ------------------------------------------------------------
 */

#include <8051.h>

/* Crude software delay - tune for your clock speed */
void delay(unsigned int ms)
{
    unsigned int i, j;
    for (i = 0; i < ms; i++)
        for (j = 0; j < 120; j++)
            ;
}

void main(void)
{
    unsigned char pattern = 0x01;   /* single LED lit, starts at P1.0 */

    P1 = 0x00;                      /* all LEDs off initially */

    while (1)
    {
        P1 = pattern;                /* light current LED */
        delay(100);                  /* ~100ms hold */

        pattern <<= 1;                /* shift to next LED */
        if (pattern == 0x00)          /* wrapped past P1.7 */
            pattern = 0x01;           /* restart at P1.0 */
    }
}
