#include "game/base_ten.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned long long u64;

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

#define NEXT_ARG(ap, type) (*(type *)((ap += sizeof(type)) - sizeof(type)))

extern const u16 data_02093bfc[];
extern u8 data_02093c00[];

extern char *func_02058db0(const char *s, int c);
extern int Runtime_GetStringLength(const unsigned char *s);
extern u8 *func_020574d4(const u8 *s, char **ap, PrintfFormat *format);
extern u8 *func_02056f88(u64 value, u8 *end, PrintfFormatView format);
extern u8 *func_02057270(unsigned int value, u8 *end, PrintfFormatView format);
extern u8 *func_02056440(double value, u8 *end, PrintfFormatView format);
extern u8 *func_02056bc8(double value, u8 *end, PrintfFormatView format);
extern unsigned int func_02055848(char *dst, const unsigned short *src, unsigned int size);
extern void *memchr(const void *buffer, s32 value, s32 size);

int __pformatter(int (*write)(void *, const char *, int), void *context, char *formatText, char *ap) {
    int count;
    int written;
    int fieldWidth;
    const char *text;
    long long longNumber;
    const char *spec;
    PrintfFormatView format;
    long number;
    double real;
    u8 buffer[512];
    u8 *p;
    u8 *end;
    const u16 *wide;
    u8 fill = ' ';

    text = formatText;
    written = 0;
    while (*(const u8 *)text != 0) {
        spec = func_02058db0(text, '%');
        if (spec == 0) {
            count = Runtime_GetStringLength((const u8 *)text);
            written += count;
            if (count != 0 && !write(context, text, count)) {
                return -1;
            }
            break;
        }
        count = spec - text;
        written += count;
        if (count != 0 && !write(context, text, count)) {
            return -1;
        }
        text = (char *)func_020574d4((const u8 *)spec, &ap, (PrintfFormat *)&format);
        switch (format.conversion) {
        case 'd':
        case 'i':
            if (format.unk4 == 3) {
                number = NEXT_ARG(ap, long);
            } else if (format.unk4 == 7) {
                longNumber = NEXT_ARG(ap, long long);
            } else if (format.unk4 == 4) {
                number = NEXT_ARG(ap, long long);
            } else if (format.unk4 == 5) {
                number = NEXT_ARG(ap, int);
            } else if (format.unk4 == 6) {
                number = NEXT_ARG(ap, long);
            } else {
                number = NEXT_ARG(ap, int);
            }
            if (format.unk4 == 2) {
                number = (short)number;
            }
            if (format.unk4 == 1) {
                number = (signed char)number;
            }
            if (format.unk4 == 7) {
                p = func_02056f88(longNumber, buffer + 512, format);
                if (p == 0) {
                    goto conversion_error;
                }
            } else {
                p = func_02057270(number, buffer + 512, format);
                if (p == 0) {
                    goto conversion_error;
                }
            }
            count = buffer + 512 - 1 - p;
            break;
        case 'o':
        case 'u':
        case 'x':
        case 'X':
            if (format.unk4 == 3) {
                number = NEXT_ARG(ap, unsigned long);
            } else if (format.unk4 == 7) {
                longNumber = NEXT_ARG(ap, u64);
            } else if (format.unk4 == 4) {
                number = NEXT_ARG(ap, u64);
            } else if (format.unk4 == 5) {
                number = NEXT_ARG(ap, unsigned int);
            } else if (format.unk4 == 6) {
                number = NEXT_ARG(ap, unsigned long);
            } else {
                number = NEXT_ARG(ap, unsigned int);
            }
            if (format.unk4 == 2) {
                number = (u16)number;
            }
            if (format.unk4 == 1) {
                number = (u8)number;
            }
            if (format.unk4 == 7) {
                p = func_02056f88(longNumber, buffer + 512, format);
                if (p == 0) {
                    goto conversion_error;
                }
            } else {
                p = func_02057270(number, buffer + 512, format);
                if (p == 0) {
                    goto conversion_error;
                }
            }
            count = buffer + 512 - 1 - p;
            break;
        case 'f':
        case 'F':
        case 'e':
        case 'E':
        case 'g':
        case 'G':
            if (format.unk4 == 8) {
                real = NEXT_ARG(ap, long double);
            } else {
                real = NEXT_ARG(ap, double);
            }
            p = func_02056440(real, buffer + 512, format);
            if (p == 0) {
                goto conversion_error;
            }
            count = buffer + 512 - 1 - p;
            break;
        case 'a':
        case 'A':
            if (format.unk4 == 8) {
                real = NEXT_ARG(ap, long double);
            } else {
                real = NEXT_ARG(ap, double);
            }
            p = func_02056bc8(real, buffer + 512, format);
            if (p == 0) {
                goto conversion_error;
            }
            count = buffer + 512 - 1 - p;
            break;
        case 's':
            if (format.unk4 == 9) {
                wide = NEXT_ARG(ap, const u16 *);
                if (wide == 0) {
                    wide = data_02093bfc;
                }
                count = func_02055848((char *)buffer, wide, sizeof(buffer));
                if (count < 0) {
                    goto conversion_error;
                }
                p = buffer;
            } else {
                p = NEXT_ARG(ap, u8 *);
            }
            if (p == 0) {
                p = data_02093c00;
            }
            if (format.alternate) {
                count = *p++;
                if (format.unk2 && count > format.precision) {
                    count = format.precision;
                }
            } else if (format.unk2) {
                count = format.precision;
                end = memchr(p, 0, count);
                if (end != 0) {
                    count = end - p;
                }
            } else {
                count = Runtime_GetStringLength(p);
            }
            break;
        case 'n':
            p = NEXT_ARG(ap, u8 *);
            switch (format.unk4) {
            case 0:
                *(int *)p = written;
                break;
            case 2:
                *(short *)p = written;
                break;
            case 3:
                *(long *)p = written;
                break;
            case 7:
                *(long long *)p = written;
                break;
            }
            continue;
        case 'c':
            p = buffer;
            *p = NEXT_ARG(ap, int);
            count = 1;
            break;
        case '%':
            p = buffer;
            *p = '%';
            count = 1;
            break;
        case 0xff:
        default:
        conversion_error: /* All conversion failures write the rest of the format and return here. */
            count = Runtime_GetStringLength((const u8 *)spec);
            written += count;
            if (count != 0 && !write(context, spec, count)) {
                return -1;
            }
            return written;
        }
        fieldWidth = count;
        if (format.justify != 0) {
            fill = format.justify == 2 ? '0' : ' ';
            if ((*p == '+' || *p == '-' || *p == ' ') && fill == '0') {
                if (!write(context, (const char *)p, 1)) {
                    return -1;
                }
                ++p;
                --count;
            }
            while (fieldWidth < format.width) {
                if (!write(context, (const char *)&fill, 1)) {
                    return -1;
                }
                ++fieldWidth;
            }
        }
        if (count != 0 && !write(context, (const char *)p, count)) {
            return -1;
        }
        if (format.justify == 0) {
            while (fieldWidth < format.width) {
                u8 blank = ' ';

                if (!write(context, (const char *)&blank, 1)) {
                    return -1;
                }
                ++fieldWidth;
            }
        }
        written += fieldWidth;
    }
    return written;
}
