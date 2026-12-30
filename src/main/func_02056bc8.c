#include "game/base_ten.h"

typedef unsigned char u8;

typedef struct {
    u8 unk0;
    short requestedDigits;
} DigitRequestView;

typedef struct {
    u8 negative;
    short power10;
    u8 used;
    u8 digitBytes[32];
} BaseTenView;

typedef struct {
    u8 justify;
    u8 sign;
    u8 unk2;
    u8 alternate;
    u8 unk4;
    u8 conversion;
    int width;
    int precision;
} PrintfFormatView;

extern const char data_02093c34[];
extern const char data_02093c04[];
extern const char data_02093c0c[];
extern const char data_02093c14[];
extern const char data_02093c18[];
extern const char data_02093c1c[];
extern const char data_02093c24[];
extern const char data_02093c2c[];
extern const char data_02093c30[];

extern double Runtime_AbsoluteDouble(double value);
extern int func_0205eefc(double a, double b);
extern char *strcpy(char *dst, const char *src);
extern u8 *func_02057270(unsigned int value, u8 *end, PrintfFormatView format);

/* The %a and %A conversions, written backwards from `end`. */
u8 *func_02056bc8(double value, u8 *end, PrintfFormatView format) {
    u8 *p;
    u8 *mantissa;
    u8 digit;
    int remaining;
    int bit;
    u8 swap;
    int i;
    u8 *bytes;
    unsigned int exponent;
    DigitRequestView request;
    PrintfFormatView exponentFormat;
    BaseTenView decimal;

    if (format.precision > 509) {
        return 0;
    }
    request.unk0 = 0;
    request.requestedDigits = 32;
    __num2dec((const DigitRequest *)&request, value, (BaseTen *)&decimal);
    if (func_0205eefc(0.0, Runtime_AbsoluteDouble(value))) {
        p = end - 6;
        strcpy((char *)p, data_02093c34);
        return p;
    }
    if (decimal.digitBytes[0] == 'I') {
        if (decimal.negative) {
            p = end - 5;
            if (format.conversion == 'A') {
                strcpy((char *)p, data_02093c04);
            } else {
                strcpy((char *)p, data_02093c0c);
            }
        } else {
            p = end - 4;
            if (format.conversion == 'A') {
                strcpy((char *)p, data_02093c14);
            } else {
                strcpy((char *)p, data_02093c18);
            }
        }
        return p;
    }
    if (decimal.digitBytes[0] == 'N') {
        if (decimal.negative) {
            p = end - 5;
            if (format.conversion == 'A') {
                strcpy((char *)p, data_02093c1c);
            } else {
                strcpy((char *)p, data_02093c24);
            }
        } else {
            p = end - 4;
            if (format.conversion == 'A') {
                strcpy((char *)p, data_02093c2c);
            } else {
                strcpy((char *)p, data_02093c30);
            }
        }
        return p;
    }
    exponentFormat.justify = 1;
    exponentFormat.sign = 1;
    exponentFormat.unk2 = 0;
    exponentFormat.alternate = 0;
    exponentFormat.unk4 = 0;
    exponentFormat.width = 0;
    exponentFormat.precision = 1;
    exponentFormat.conversion = 'd';
    /* Turn the double round, so that its most significant byte comes first. */
    bytes = (u8 *)&value;
    for (i = 0; i < 4; i++) {
        swap = bytes[i];
        bytes[i] = bytes[7 - i];
        bytes[7 - i] = swap;
    }
    exponent = (unsigned int)((u8 *)&value)[0] << 25;
    exponent |= (unsigned int)((u8 *)&value)[1] << 17;
    exponent = (exponent >> 21) & 0x7ff;
    p = func_02057270(exponent - 0x3ff, end, exponentFormat);
    if (format.conversion == 'a') {
        *--p = 'p';
    } else {
        *--p = 'P';
    }
    mantissa = (u8 *)&value;
    bit =format.precision * 4 + 11;
    for (remaining = format.precision; remaining >= 1; remaining--, bit -= 4) {
        if (bit < 64) {
            digit = mantissa[bit >> 3] >> (7 - (bit & 7));
            if ((bit & ~7) != ((bit - 4) & ~7)) {
                digit |= (mantissa[(bit >> 3) - 1] << 8) >> (7 - (bit & 7));
            }
            digit &= 15;
            if (digit < 10) {
                digit += '0';
            } else if (format.conversion == 'a') {
                digit += 'a' - 10;
            } else {
                digit += 'A' - 10;
            }
        } else {
            digit = '0';
        }
        *--p = digit;
    }
    if (format.precision != 0 || format.alternate != 0) {
        *--p = '.';
    }
    *--p = '1';
    if (format.conversion == 'a') {
        *--p = 'x';
    } else {
        *--p = 'X';
    }
    *--p = '0';
    if (decimal.negative) {
        *--p = '-';
    } else if (format.sign == 1) {
        *--p = '+';
    } else if (format.sign == 2) {
        *--p = ' ';
    }
    return p;
}
