/*
 * htmteq209a.c - see htmteq209a.h
 */
#include "htmteq209a.h"

static const htm_u8 HTM_ROM DIGITS[10] = {
	0xFC, 0x60, 0xDA, 0xF2, 0x66, 0xB6, 0xBE, 0xE0, 0xFE, 0xF6
};

/* Outer frame path: A1-2, A3-4, A5-6, B5-6, C5-6, D5-6, D3-4, D1-2, E1-2, F1-2 */
#define PATH_LEN 10
static const htm_u8 HTM_ROM PATH_POS[PATH_LEN] = { 0, 1, 2, 2, 2, 2, 1, 0, 0, 0 };
static const htm_u8 HTM_ROM PATH_SEG[PATH_LEN] = {
	HTM_A, HTM_A, HTM_A, HTM_B, HTM_C, HTM_D, HTM_D, HTM_D, HTM_E, HTM_F
};


void htm_frame(htm_u8 *out, htm_u8 left, htm_u8 mid, htm_u8 right)
{
	out[0] = left;
	out[1] = mid;
	out[2] = right;
	out[3] = (htm_u8)(0 - (htm_u8)(left + mid + right));   /* all 4 bytes add up to 0 */
}


htm_u8 htm_show(htm_u8 left, htm_u8 mid, htm_u8 right)
{
	htm_u8 f[HTM_FRAME_LEN];

	htm_frame(f, left, mid, right);
	return htm_i2c_write(HTM_ADDR, f, HTM_FRAME_LEN);
}


htm_u8 htm_clear(void)
{
	return htm_show(0, 0, 0);
}


htm_u8 htm_char(char c)
{
	if (c >= '0' && c <= '9')  return DIGITS[c - '0'];

	switch (c)
	{
		case 'A': case 'a': return 0xEE;
		case 'B': case 'b': return 0x3E;
		case 'C':           return 0x9C;
		case 'c':           return 0x1A;
		case 'D': case 'd': return 0x7A;
		case 'E': case 'e': return 0x9E;
		case 'F': case 'f': return 0x8E;
		case 'H':           return 0x6E;
		case 'h':           return 0x2E;
		case 'I': case 'i': return 0x60;
		case 'J': case 'j': return 0x70;
		case 'L': case 'l': return 0x1C;
		case 'N': case 'n': return 0x2A;
		case 'O':           return 0xFC;
		case 'o':           return 0x3A;
		case 'P': case 'p': return 0xCE;
		case 'R': case 'r': return 0x0A;
		case 'S': case 's': return 0xB6;
		case 'T': case 't': return 0x1E;
		case 'U':           return 0x7C;
		case 'u':           return 0x38;
		case 'Y': case 'y': return 0x76;
		case '-':           return 0x02;
		case '_':           return 0x10;
		case '=':           return 0x12;
		default:            return 0x00;
	}
}


htm_u8 htm_text(const char *s)
{
	htm_u8 h[3];
	htm_u8 n;
	htm_u8 len   = 0;
	htm_u8 after = 0;                    /* characters after the colon */
	htm_u8 colon = 0;

	h[0] = h[1] = h[2] = 0;
	for (; *s; s++)
	{
		if (*s == ':')
		{
			if (colon)  return 0;
			colon = 1;
			continue;
		}
		if (len >= 3)  return 0;
		for (n = 0; n < 2; n++)  h[n] = h[n + 1];     /* shift left: right-aligned */
		h[2] = htm_char(*s);
		len++;
		if (colon)  after++;
	}
	if (colon)
	{
		if (after != 2)  return 0;       /* the colon can only follow the left digit */
		h[0] |= HTM_COLON;
	}
	return htm_show(h[0], h[1], h[2]);
}


htm_u8 htm_number(htm_i16 n)
{
	htm_u8  h[3];
	htm_u8  pos = 2;
	htm_u8  neg = 0;
	htm_u16 v;

	if (n < -99 || n > 999)  return 0;
	if (n < 0) { neg = 1; v = (htm_u16)(-n); }
	else       { v = (htm_u16)n; }

	h[0] = h[1] = h[2] = 0;
	for (;;)
	{
		h[pos] = DIGITS[v % 10];
		v /= 10;
		if (v == 0)  break;
		pos--;
	}
	if (neg)  h[pos - 1] = HTM_G;
	return htm_show(h[0], h[1], h[2]);
}


htm_u8 htm_time(htm_u16 seconds)
{
	htm_u8 ss;

	if (seconds > 599)  seconds = 599;
	ss = (htm_u8)(seconds % 60);
	return htm_show((htm_u8)(DIGITS[seconds / 60] | HTM_COLON), DIGITS[ss / 10], DIGITS[ss % 10]);
}


htm_u8 htm_error(htm_u8 no)
{
	if (no > 99)  return 0;
	if (no < 10)  return htm_show(0, 0x9E, DIGITS[no]);
	return htm_show(0x9E, DIGITS[no / 10], DIGITS[no % 10]);
}


/* The LEDs are wired in pairs inside the module: A1 also lights A2. */
htm_u8 htm_leds(const char *names)
{
	htm_u8 h[3];

	h[0] = h[1] = h[2] = 0;
	while (*names)
	{
		if (*names == ' ')  { names++; continue; }
		if (names[0] == 'D' && names[1] == 'P')
		{
			h[0] |= HTM_COLON;
			names += 2;
			if (*names == '1' || *names == '2')  names++;
		}
		else if (names[0] >= 'A' && names[0] <= 'G' && names[1] >= '1' && names[1] <= '6')
		{
			h[(names[1] - '1') / 2] |= (htm_u8)(0x80 >> (names[0] - 'A'));
			names += 2;
		}
		else  return 0;
		if (*names && *names != ' ')  return 0;
	}
	return htm_show(h[0], h[1], h[2]);
}


htm_u8 htm_loading(htm_u8 style, htm_u16 step)
{
	htm_u8 h[3];
	htm_u8 n, s, behind, on;

	if (style > HTM_LOAD_INVERTED)  return 0;
	s = (htm_u8)(step % (style == HTM_LOAD_FILL ? 2 * PATH_LEN : PATH_LEN));

	h[0] = h[1] = h[2] = 0;
	for (n = 0; n < PATH_LEN; n++)
	{
		behind = (htm_u8)((s + 2 * PATH_LEN - n) % PATH_LEN);   /* steps behind the head */
		if      (style == HTM_LOAD_DOT)       on = (behind == 0);
		else if (style == HTM_LOAD_SNAKE)     on = (behind < 3);
		else if (style == HTM_LOAD_INVERTED)  on = (behind != 0);
		else if (s < PATH_LEN)                on = (n <= s);
		else                                  on = (n > s - PATH_LEN);
		if (on)  h[PATH_POS[n]] |= PATH_SEG[n];
	}
	return htm_show(h[0], h[1], h[2]);
}
