typedef unsigned char u8;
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
} PrintfFormat;

extern u64 func_0205f048(u64 value, u64 divisor);

u8 *func_0205625c(u64 value, u8 *end, PrintfFormat format) {
    u64 base;
    u8 *p;
    int digit;
    int count;
    int negative = 0;

    p = end;
    *--p = 0;
    count = 0;
    if (value == 0 && format.precision == 0 &&
        !(format.alternate && format.conversion == 'o')) {
        return p;
    }
    switch (format.conversion) {
    case 'd':
    case 'i':
        base = 10;
        if ((long long)value < 0) {
            value = -value;
            negative = 1;
        }
        break;
    case 'o':
        base = 8;
        format.sign = 0;
        break;
    case 'u':
        base = 10;
        format.sign = 0;
        break;
    case 'x':
    case 'X':
        base = 16;
        format.sign = 0;
        break;
    }
    do {
        digit = func_0205f048(value, base);
        value /= base;
        if (digit < 10) {
            digit += '0';
        } else if (format.conversion == 'x') {
            digit += 0x57;
        } else {
            digit += 0x37;
        }
        *--p = digit;
        ++count;
    } while (value != 0);
    if (base == 8 && format.alternate && *p != '0') {
        *--p = '0';
        ++count;
    }
    if (format.justify == 2) {
        format.precision = format.width;
        if (negative || format.sign) {
            --format.precision;
        }
        if (base == 16 && format.alternate) {
            format.precision -= 2;
        }
    }
    if (format.precision + (end - p) > 509) {
        return 0;
    }
    while (count < format.precision) {
        *--p = '0';
        ++count;
    }
    if (base == 16 && format.alternate) {
        *--p = format.conversion;
        *--p = '0';
    }
    if (negative) {
        *--p = '-';
    } else if (format.sign == 1) {
        *--p = '+';
    } else if (format.sign == 2) {
        *--p = ' ';
    }
    return p;
}
