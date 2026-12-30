#include <peekpoke.h>

/* VIC-20 +8K/+32K screen RAM (22 columns x 23 rows). */
#define SCREEN ((unsigned char *)0x1000)
#define COLOR  ((unsigned char *)0x9400)

/* Raw latched hardware reads */
unsigned char via1_a;
unsigned char via2_b;
unsigned char k0, k1, k2, k3, k4, k5, k6, k7;

/* Joystick macros (active-high) */
#define JOY_UP()    (!(via1_a & 0x04))   /* PA2 */
#define JOY_DOWN()  (!(via1_a & 0x08))   /* PA3 */
#define JOY_LEFT()  (!(via1_a & 0x10))   /* PA4 */
#define JOY_FIRE()  (!(via1_a & 0x20))   /* PA5 */
#define JOY_RIGHT() (!(via2_b & 0x80))   /* PB7 */

#define K_W() (k1 & 0x02)
#define K_A() (k2 & 0x02)
#define K_D() (k2 & 0x04)
#define K_X() (k3 & 0x04)
#define K_J() (k2 & 0x10)
#define K_Q() (k6 & 0x01)
#define K_P() (k1 & 0x20)

void read_inputs(void)
{
    unsigned char old_ddrb;

    __asm__("sei");

    old_ddrb = PEEK(0x9122);

    /* 1. Read P2 Joystick Right (VIA2 PB7 as input) */
    POKE(0x9122, old_ddrb & 0x7F);
    via2_b = PEEK(0x9120);

    /* 2. Read P2 Joystick Up/Down/Left/Fire (VIA1 PA2..PA5) */
    via1_a = PEEK(0x9111);

    /* 3. Unrolled keyboard scan */
    POKE(0x9122, 0xFF);
    POKE(0x9120, 0xFE); k0 = (unsigned char)~PEEK(0x9121);
    POKE(0x9120, 0xFD); k1 = (unsigned char)~PEEK(0x9121);
    POKE(0x9120, 0xFB); k2 = (unsigned char)~PEEK(0x9121);
    POKE(0x9120, 0xF7); k3 = (unsigned char)~PEEK(0x9121);
    POKE(0x9120, 0xEF); k4 = (unsigned char)~PEEK(0x9121);
    POKE(0x9120, 0xDF); k5 = (unsigned char)~PEEK(0x9121);
    POKE(0x9120, 0xBF); k6 = (unsigned char)~PEEK(0x9121);
    POKE(0x9120, 0x7F); k7 = (unsigned char)~PEEK(0x9121);

    /* 4. Restore VIA2 state */
    POKE(0x9120, 0xFF);
    POKE(0x9122, old_ddrb);

    __asm__("cli");
}

static void put_sc(unsigned char col, unsigned char row, unsigned char sc)
{
    SCREEN[row * 22u + col] = sc;
}

static unsigned char hex_sc(unsigned char nibble)
{
    nibble &= 0x0Fu;
    return (unsigned char)(nibble < 10u ? 48u + nibble : nibble - 9u);
}

static void show_bits(unsigned char row, unsigned char n, unsigned char val)
{
    unsigned char bit;

    put_sc(0, row, 11);                 /* k */
    put_sc(1, row, (unsigned char)(48u + n));
    put_sc(2, row, 58);                 /* : */
    for (bit = 0; bit < 8; ++bit) {
        put_sc((unsigned char)(3u + bit), row,
               (unsigned char)((val & (unsigned char)(0x80u >> bit)) ? 49 : 48));
    }
    put_sc(12, row, hex_sc((unsigned char)(val >> 4)));
    put_sc(13, row, hex_sc((unsigned char)(val & 0x0Fu)));
}

int main(void)
{
    unsigned int i;

    for (i = 0; i < 22 * 23; ++i) {
        SCREEN[i] = 32;
        COLOR[i] = 6;
    }

    for (;;) {
        read_inputs();

        show_bits(0, 0, k0);
        show_bits(1, 1, k1);
        show_bits(2, 2, k2);
        show_bits(3, 3, k3);
        show_bits(4, 4, k4);
        show_bits(5, 5, k5);
        show_bits(6, 6, k6);
        show_bits(7, 7, k7);

        put_sc(0, 9, JOY_UP()    ? 21 : 32); /* U */
        put_sc(1, 9, JOY_DOWN()  ?  4 : 32); /* D */
        put_sc(2, 9, JOY_LEFT()  ? 12 : 32); /* L */
        put_sc(3, 9, JOY_FIRE()  ?  6 : 32); /* F */
        put_sc(4, 9, JOY_RIGHT() ? 18 : 32); /* R */
    }
}
