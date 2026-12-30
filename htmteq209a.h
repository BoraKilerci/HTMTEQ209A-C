/*
 * htmteq209a.h - C library for the Xiamen Hualian HTMTEQ209A floor projection display
 *
 * 3 seven-segment digits + colon, I2C, 5 V.
 * Written in C89, for small microcontrollers. No dynamic memory, no global variables.
 *
 * To use it on your board you only write one function: htm_i2c_write()
 * (ready-made example: port/htm_port_softi2c.c).
 *
 * The protocol is not in the manufacturer's specification; it was found by experiment.
 * See README.md.
 */
#ifndef HTMTEQ209A_H
#define HTMTEQ209A_H

#if defined(__C51__)
typedef unsigned char  htm_u8;
typedef unsigned int   htm_u16;
typedef int            htm_i16;
#define HTM_ROM        code
#else
#include <stdint.h>
typedef uint8_t        htm_u8;
typedef uint16_t       htm_u16;
typedef int16_t        htm_i16;
#if defined(__SDCC_mcs51)
#define HTM_ROM        __code
#else
#define HTM_ROM
#endif
#endif

#ifdef __cplusplus
extern "C" {
#endif

#define HTM_ADDR       0x2D            /* 7-bit address (write byte 0x5A) */
#define HTM_FRAME_LEN  4

/* Digit bits */
#define HTM_A          0x80            /* top          */
#define HTM_B          0x40            /* top right    */
#define HTM_C          0x20            /* bottom right */
#define HTM_D          0x10            /* bottom       */
#define HTM_E          0x08            /* bottom left  */
#define HTM_F          0x04            /* top left     */
#define HTM_G          0x02            /* middle       */
#define HTM_COLON      0x01            /* LEFT digit only: colon */

/* Loading animations */
#define HTM_LOAD_DOT       0           /* one segment runs around the frame   (10 steps) */
#define HTM_LOAD_SNAKE     1           /* same path, 3 segments long          (10 steps) */
#define HTM_LOAD_FILL      2           /* frame fills up, then empties        (20 steps) */
#define HTM_LOAD_INVERTED  3           /* frame lit, one dark segment runs    (10 steps) */

/* ---- The function YOU write for your board ---------------------------------------------------
 * Send len bytes to addr7 in ONE write transaction. Do not pause between bytes: a frame sent
 * with 5 ms gaps was not displayed.
 * Return 1 if the module ACKed every byte, 0 if not.
 */
extern htm_u8 htm_i2c_write(htm_u8 addr7, const htm_u8 *buf, htm_u8 len);

/* ---- Display functions ----------------------------------------------------------------------
 * Return 1 if the frame was sent and ACKed, 0 if there was no ACK or an argument was out of
 * range. An ACK only shows that the module is on the bus; it does not prove that the image
 * changed.
 */
htm_u8 htm_show(htm_u8 left, htm_u8 mid, htm_u8 right);   /* raw segment bits             */
htm_u8 htm_clear(void);                                   /* all off                      */
htm_u8 htm_text(const char *s);         /* right-aligned, up to 3 characters: "E2", "1:05" */
htm_u8 htm_number(htm_i16 n);           /* -99..999, right-aligned                         */
htm_u8 htm_time(htm_u16 seconds);       /* M:SS, capped at 9:59                            */
htm_u8 htm_error(htm_u8 no);            /* 0..99: "E2", "E12"                              */
htm_u8 htm_leds(const char *names);     /* LED names from the datasheet: "A1 B5 DP"        */
htm_u8 htm_loading(htm_u8 style, htm_u16 step);           /* you advance step; it wraps    */

/* ---- Helpers -------------------------------------------------------------------------------- */
htm_u8 htm_char(char c);                /* segment code of a character; unknown = 0 (blank) */
void   htm_frame(htm_u8 *out, htm_u8 left, htm_u8 mid, htm_u8 right);  /* 4-byte frame     */

#ifdef __cplusplus
}
#endif
#endif
