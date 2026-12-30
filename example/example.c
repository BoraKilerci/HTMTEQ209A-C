/*
 * example.c - how to use htmteq209a. delay_ms() is your board's delay function.
 */
#include "../htmteq209a.h"

extern void delay_ms(htm_u16 ms);

void demo(void)
{
	htm_u16 n;

	for (n = 0; n < 30; n++)               /* 3 seconds of loading */
	{
		htm_loading(HTM_LOAD_INVERTED, n);
		delay_ms(100);
	}
	htm_text("AC");
	delay_ms(2000);
	htm_number(-5);
	delay_ms(2000);

	for (n = 0; n < 60; n++)               /* stopwatch 0:00 .. 0:59 */
	{
		htm_time(n);
		delay_ms(1000);
	}
	htm_error(2);                          /* E2 */
}
