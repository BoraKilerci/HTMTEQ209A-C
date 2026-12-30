/* test.c - checks the frames that reach a simulated I2C receiver. Run: sh test/run.sh */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../htmteq209a.h"

static int master[2] = {1, 1};       /* 0 = SDA, 1 = SCL */
static int slave_sda = 1;
static int ack_on = 1;
static int bits = -1, shift = 0;     /* bits = -1: no transaction */
static htm_u8 rx[16];
static int rx_len = 0, frames = 0;

int bus_get(int line) { return line ? master[1] : (master[0] && slave_sda); }

void bus_set(int line, int level)
{
	int sda0 = bus_get(0), scl0 = bus_get(1), sda1, scl1;

	master[line] = level;
	sda1 = bus_get(0);
	scl1 = bus_get(1);
	if (scl0 && scl1 && sda0 && !sda1)       { bits = 0; shift = 0; rx_len = 0; }   /* START */
	else if (scl0 && scl1 && !sda0 && sda1)  { if (bits >= 0) frames++; bits = -1; } /* STOP */
	else if (!scl0 && scl1 && bits >= 0)
	{
		if (bits < 8)  shift = shift * 2 + sda1;
		bits++;
	}
	else if (scl0 && !scl1 && bits == 8)     { rx[rx_len++] = (htm_u8)shift; slave_sda = !ack_on; }
	else if (scl0 && !scl1 && bits == 9)     { slave_sda = 1; bits = 0; shift = 0; }
}

static void expect(htm_u8 ok, int l, int m, int r)
{
	assert(ok == 1 && rx_len == 5);
	assert(rx[0] == (HTM_ADDR << 1) && rx[1] == l && rx[2] == m && rx[3] == r);
	assert(((rx[1] + rx[2] + rx[3] + rx[4]) & 0xFF) == 0);
}

static void rejected(htm_u8 ok, int frames_before)
{
	assert(ok == 0 && frames == frames_before);
}

int main(void)
{
	int n, style, period;
	htm_u8 first[3];

	expect(htm_number(123), 0x60, 0xDA, 0xF2);      /* seen on the module: 60 DA F2 D4 */
	assert(rx[4] == 0xD4);
	expect(htm_error(2), 0x00, 0x9E, 0xDA);         /* seen on the module: 00 9E DA 88 */
	assert(rx[4] == 0x88);
	expect(htm_leds("DP"), 0x01, 0x00, 0x00);       /* seen on the module: 01 00 00 FF */
	assert(rx[4] == 0xFF);
	expect(htm_clear(), 0, 0, 0);

	expect(htm_number(0), 0x00, 0x00, 0xFC);
	expect(htm_number(-5), 0x00, 0x02, 0xB6);
	expect(htm_number(-42), 0x02, 0x66, 0xDA);
	rejected(htm_number(1000), frames);
	rejected(htm_number(-100), frames);

	expect(htm_time(65), 0x61, 0xFC, 0xB6);
	expect(htm_time(5000), 0xF7, 0xB6, 0xF6);
	expect(htm_text("1:05"), 0x61, 0xFC, 0xB6);
	expect(htm_text("E2"), 0x00, 0x9E, 0xDA);
	expect(htm_text(""), 0, 0, 0);
	rejected(htm_text("1234"), frames);
	rejected(htm_text("12:3"), frames);
	expect(htm_error(12), 0x9E, 0x60, 0xDA);
	rejected(htm_error(100), frames);
	expect(htm_leds("A1 G4 F6 DP"), 0x81, 0x02, 0x04);
	rejected(htm_leds("H1"), frames);
	rejected(htm_leds("A7"), frames);

	for (style = HTM_LOAD_DOT; style <= HTM_LOAD_INVERTED; style++)
	{
		period = style == HTM_LOAD_FILL ? 20 : 10;
		for (n = 0; n < period; n++)
		{
			assert(htm_loading((htm_u8)style, (htm_u16)n));
			memcpy(first, rx + 1, 3);
			assert(htm_loading((htm_u8)style, (htm_u16)(n + period)));
			assert(memcmp(first, rx + 1, 3) == 0);
		}
	}
	rejected(htm_loading(4, 0), frames);

	ack_on = 0;                                     /* no module on the bus */
	assert(htm_number(1) == 0 && rx_len == 1);

	printf("OK (%d frames)\n", frames);
	return 0;
}
