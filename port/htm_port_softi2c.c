/*
 * htm_port_softi2c.c - htm_i2c_write() as bit-banged I2C, for MCUs without an I2C peripheral
 *
 * Define the 6 macros below for your board (here or on the compiler command line). Drive the
 * lines like open drain: "HI" must RELEASE the line (make the pin an input), never force it
 * high. The 10k pull-ups are inside the module, to 5 V.
 *
 * Example for an AVR (SDA = PD2, SCL = PD3):
 *   #define HTM_SDA_HI()  (DDRD &= ~(1 << 2))
 *   #define HTM_SDA_LO()  { PORTD &= ~(1 << 2); DDRD |= (1 << 2); }
 *   #define HTM_SDA_IN()  (PIND & (1 << 2))
 *   #define HTM_SCL_HI()  (DDRD &= ~(1 << 3))
 *   #define HTM_SCL_LO()  { PORTD &= ~(1 << 3); DDRD |= (1 << 3); }
 *   #define HTM_SCL_IN()  (PIND & (1 << 3))
 */
#include "../htmteq209a.h"

#if !defined(HTM_SDA_HI) || !defined(HTM_SDA_LO) || !defined(HTM_SDA_IN) || \
    !defined(HTM_SCL_HI) || !defined(HTM_SCL_LO) || !defined(HTM_SCL_IN)
#error "Define HTM_SDA_HI/LO/IN and HTM_SCL_HI/LO/IN for your board"
#endif

/* Half-bit delay. The module was tested at about 50 kHz; tune this with an oscilloscope. */
#ifndef HTM_DELAY_LOOPS
#define HTM_DELAY_LOOPS 10
#endif


static void half_bit(void)
{
	volatile htm_u8 n;
	for (n = HTM_DELAY_LOOPS; n; n--) ;
}


static void scl_release(void)
{
	htm_u8 n;

	HTM_SCL_HI();
	for (n = 200; n; n--)              /* limited wait if the module holds the line */
	{
		if (HTM_SCL_IN())  break;
	}
	half_bit();
}


static htm_u8 write_byte(htm_u8 b)
{
	htm_u8 n;
	htm_u8 ack;

	for (n = 8; n; n--)
	{
		if (b & 0x80)  { HTM_SDA_HI(); }
		else           { HTM_SDA_LO(); }
		half_bit();
		scl_release();
		HTM_SCL_LO();
		b <<= 1;
	}
	HTM_SDA_HI();
	half_bit();
	scl_release();
	ack = HTM_SDA_IN() ? 0 : 1;
	HTM_SCL_LO();
	return ack;
}


htm_u8 htm_i2c_write(htm_u8 addr7, const htm_u8 *buf, htm_u8 len)
{
	htm_u8 ok;

	HTM_SDA_HI();                      /* START */
	scl_release();
	HTM_SDA_LO();
	half_bit();
	HTM_SCL_LO();

	ok = write_byte((htm_u8)(addr7 << 1));
	while (ok && len)
	{
		ok = write_byte(*buf);
		buf++;
		len--;
	}

	HTM_SDA_LO();                      /* STOP */
	half_bit();
	scl_release();
	HTM_SDA_HI();
	half_bit();
	return ok;
}
