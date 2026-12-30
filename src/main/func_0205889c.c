typedef unsigned char u8;
typedef unsigned short u16;

typedef struct ScanFormat {
    u8 suppress;
    u8 width_set;
    u8 length;
    u8 conversion;
    int width;
    u8 set[32];
} ScanFormat;

extern const ScanFormat data_02093c40;
extern const u16 gCharClasses[];

#define ISDIGIT(c) (((c) < 0 || (c) >= 128) ? 0 : (gCharClasses[(c)] & 8))

const u8 *func_0205889c(const u8 *input, ScanFormat *out) {
    ScanFormat f = data_02093c40;
    const u8 *format;
    int c;
    int modifier;
    int invert;
    int end;
    int i;
    u8 *p;

    format = input + 1;
    c = *format;
    if (c == '%') {
        f.conversion = c;
        *out = f;
        return format + 1;
    }
    if (c == '*') {
        f.suppress = 1;
        c = *++format;
    }
    if (ISDIGIT(c)) {
        f.width = 0;
        do {
            f.width = f.width * 10 + (c - '0');
            c = *++format;
        } while (ISDIGIT(c));
        if (f.width == 0) {
            f.conversion = 0xff;
            *out = f;
            return format + 1;
        }
        f.width_set = 1;
    }
    modifier = 1;
    switch (c) {
    case 'h':
        f.length = 2;
        if (format[1] == 'h') {
            f.length = 1;
            c = *++format;
        }
        break;
    case 'l':
        f.length = 3;
        if (format[1] == 'l') {
            f.length = 7;
            c = *++format;
        }
        break;
    case 'L':
        f.length = 9;
        break;
    case 'j':
        f.length = 4;
        break;
    case 'z':
        f.length = 5;
        break;
    case 't':
        f.length = 6;
        break;
    default:
        modifier = 0;
        break;
    }
    if (modifier) {
        c = *++format;
    }
    f.conversion = c;
    switch (c) {
    case 'd':
    case 'i':
    case 'o':
    case 'u':
    case 'x':
    case 'X':
        if (f.length == 9) {
            f.conversion = 0xff;
        }
        break;
    case 'a':
    case 'A':
    case 'e':
    case 'E':
    case 'f':
    case 'F':
    case 'g':
    case 'G':
        if (f.length == 1 || f.length == 2 || f.length == 4 || f.length == 5 || f.length == 6 || f.length == 7) {
            f.conversion = 0xff;
        } else if (f.length == 3) {
            f.length = 8;
        }
        break;
    case 'p':
        f.length = 3;
        f.conversion = 'x';
        break;
    case 'c':
        if (f.length == 3) {
            f.length = 10;
        } else if (f.length != 0) {
            f.conversion = 0xff;
        }
        break;
    case 's':
        if (f.length == 3) {
            f.length = 10;
        } else if (f.length != 0) {
            f.conversion = 0xff;
        }
        p = f.set;
        for (i = 32; i > 0; --i) {
            *p++ = 0xff;
        }
        f.set[1] = 0xc1;
        f.set[4] = 0xfe;
        break;
    case '[':
        if (f.length == 3) {
            f.length = 10;
        } else if (f.length != 0) {
            f.conversion = 0xff;
        }
        c = *++format;
        invert = 0;
        if (c == '^') {
            invert = 1;
            c = *++format;
        }
        if (c == ']') {
            f.set[11] |= 0x20;
            c = *++format;
        }
        while (c != 0 && c != ']') {
            f.set[(u8)c >> 3] |= 1 << (c & 7);
            if (format[1] == '-' && (end = format[2]) != 0 && end != ']') {
                for (++c; c <= end; ++c) {
                    f.set[(u8)c >> 3] |= 1 << (c & 7);
                }
                format += 3;
                c = *format;
            } else {
                c = *++format;
            }
        }
        if (c == 0) {
            f.conversion = 0xff;
        } else if (invert) {
            int n;
            u8 *q = f.set;

            for (n = 32; n > 0; --n, ++q) {
                *q = ~*q;
            }
        }
        break;
    case 'n':
        break;
    default:
        f.conversion = 0xff;
        break;
    }
    *out = f;
    return format + 1;
}
