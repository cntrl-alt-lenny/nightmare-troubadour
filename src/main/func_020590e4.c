typedef unsigned int u32;
typedef unsigned char u8;

typedef struct BaseTen {
    unsigned char negative;
    unsigned char unk01;
    short power10;
    unsigned char used;
    unsigned char digitBytes[32];
} BaseTen;

typedef struct {
    u8 text[9];
} InfinityText;

extern const unsigned short gCharClasses[];
extern const u8 gUpperCaseTable[];
extern InfinityText data_02093c70;
typedef struct {
    u8 text[5];
} NanText;

extern NanText data_02093c68;
extern float data_02093a1c;
extern double data_02093a24;
extern float func_0205faf0(float a, float b);
extern double _f2d(float x);
extern double nan(const char *tag);
extern double func_0205e48c(double a, double b);
extern double func_0205c25c(const BaseTen *decimal);
extern int func_0205ee74(double a, double b);
extern int func_0205f008(double a, double b);
extern int func_0205f1b0(double a, double b);

double func_020590e4(int width, int (*read)(void *, int, int), void *source,
                     int *scanned, int *overflow) {
    int hexState = 0;
    int count = 0;
    int spaces = 0;
    int state = 1;
    int c;
    BaseTen decimal = {0};
    int negative = 0;
    int expNegative = 0;
    int exponent = 0;
    int adjust = 0;
    int sign = 0;
    u8 mantissa[8];
    u8 *buf = mantissa;
    u8 *p;
    u32 limit;
    int hexExp = 0;
    int pos;
    int hexNegative = 0;
    u32 digits = 0;
    double result;

    *overflow = 0;
    ++count;
    c = read(source, 0, 0);
    while (count <= width && c != -1 && !(state & 0x1800)) {
        switch (state) {
        case 1:
            if ((c < 0 || c >= 128 ? 0 : gCharClasses[c] & 0x100)) {
                c = read(source, 0, 0);
                ++spaces;
                break;
            }
            switch ((c < 0 || c >= 128 ? c : gUpperCaseTable[c])) {
            case '-':
                negative = 1;
            case '+':
                ++count;
                c = read(source, 0, 0);
                sign = 1;
                break;
            case 'I':
                ++count;
                c = read(source, 0, 0);
                state = 0x4000;
                break;
            case 'N':
                ++count;
                c = read(source, 0, 0);
                state = 0x2000;
                break;
            default:
                state = 2;
                break;
            }
            break;
        case 0x4000: {
            int i = 1;
            InfinityText infinity = data_02093c70;
            while (i < 8 && infinity.text[i] == (c < 0 || c >= 128 ? c : gUpperCaseTable[c])) {
                ++i;
                ++count;
                c = read(source, 0, 0);
            }
            if (i == 3 || i == 8) {
                result = negative ? _f2d(func_0205faf0(0.0f, data_02093a1c)) : _f2d(data_02093a1c);
                *scanned = spaces + i + sign;
                return result;
            }
            state = 0x1000;
            break;
        }
        case 0x2000: {
            int i = 1;
            int j = 0;
            NanText prefix = data_02093c68;
            char tag[32] = {0};
            while (i < 4 && prefix.text[i] == (c < 0 || c >= 128 ? c : gUpperCaseTable[c])) {
                ++i;
                ++count;
                c = read(source, 0, 0);
            }
            if (i == 3 || i == 4) {
                if (i == 4) {
                    while (j < 32 && ((c < 0 || c >= 128 ? 0 : gCharClasses[c] & 8) || (c < 0 || c >= 128 ? 0 : gCharClasses[c] & 1) || c == '.')) {
                        tag[j++] = c;
                        ++count;
                        c = read(source, 0, 0);
                    }
                    if (c != ')') {
                        state = 0x1000;
                        break;
                    }
                    ++j;
                }
                tag[j] = 0;
                result = negative ? func_0205e48c(0.0, nan(tag)) : nan(tag);
                *scanned = spaces + i + j + sign;
                return result;
            }
            state = 0x1000;
            break;
        }
        case 2:
            if (c == '.') {
                state = 16;
                ++count;
                c = read(source, 0, 0);
            } else if (!(c < 0 || c >= 128 ? 0 : gCharClasses[c] & 8)) {
                state = 0x1000;
            } else if (c == '0') {
                int next;
                ++count;
                next = read(source, 0, 0);
                c = next;
                if ((next < 0 || next >= 128 ? next : gUpperCaseTable[next]) == 'X') {
                    state = 0x8000;
                    hexState = 1;
                } else {
                    state = 4;
                }
            } else {
                state = 8;
            }
            break;
        case 4:
            if (c == '0') {
                ++count;
                c = read(source, 0, 0);
            } else {
                state = 8;
            }
            break;
        case 8:
            if (!(c < 0 || c >= 128 ? 0 : gCharClasses[c] & 8)) {
                if (c == '.') {
                    state = 32;
                    ++count;
                    c = read(source, 0, 0);
                } else {
                    state = 64;
                }
            } else {
                if (decimal.used < 20) {
                    decimal.digitBytes[decimal.used++] = c;
                } else {
                    ++adjust;
                }
                ++count;
                c = read(source, 0, 0);
            }
            break;
        case 16:
            if (!(c < 0 || c >= 128 ? 0 : gCharClasses[c] & 8)) {
                state = 0x1000;
            } else {
                state = 32;
            }
            break;
        case 32:
            if (!(c < 0 || c >= 128 ? 0 : gCharClasses[c] & 8)) {
                state = 64;
            } else {
                if (decimal.used < 20) {
                    if (c != '0' || decimal.used != 0) {
                        decimal.digitBytes[decimal.used++] = c;
                    }
                    --adjust;
                }
                ++count;
                c = read(source, 0, 0);
            }
            break;
        case 64:
            if ((c < 0 || c >= 128 ? c : gUpperCaseTable[c]) == 'E') {
                state = 128;
                ++count;
                c = read(source, 0, 0);
            } else {
                state = 0x800;
            }
            break;
        case 128:
            if (c == '+') {
                ++count;
                c = read(source, 0, 0);
            } else if (c == '-') {
                ++count;
                c = read(source, 0, 0);
                expNegative = 1;
            }
            state = 256;
            break;
        case 256:
            if (!(c < 0 || c >= 128 ? 0 : gCharClasses[c] & 8)) {
                state = 0x1000;
            } else if (c == '0') {
                state = 512;
                ++count;
                c = read(source, 0, 0);
            } else {
                state = 1024;
            }
            break;
        case 512:
            if (c == '0') {
                ++count;
                c = read(source, 0, 0);
            } else {
                state = 1024;
            }
            break;
        case 1024:
            if (!(c < 0 || c >= 128 ? 0 : gCharClasses[c] & 8)) {
                state = 0x800;
            } else {
                exponent = exponent * 10 + (c - '0');
                if (exponent > 32767) {
                    *overflow = 1;
                }
                ++count;
                c = read(source, 0, 0);
            }
            break;
        case 0x8000:
            switch (hexState) {
            case 1: {
                buf[0] = 0;
                buf[1] = 0;
                buf[2] = 0;
                buf[3] = 0;
                buf[4] = 0;
                buf[5] = 0;
                buf[6] = 0;
                buf[7] = 0;
                p = buf;
                limit = 14;
                digits = 0;
                pos = 0;
                hexState = 2;
                ++count;
                c = read(source, 0, 0);
                break;
            }
            case 2:
                if (c == '0') {
                    ++count;
                    c = read(source, 0, 0);
                } else {
                    hexState = 4;
                }
                break;
            case 4:
                if (!(c < 0 || c >= 128 ? 0 : gCharClasses[c] & 0x400)) {
                    if (c == '.') {
                        hexState = 8;
                        ++count;
                        c = read(source, 0, 0);
                    } else {
                        hexState = 16;
                    }
                } else if (digits < limit) {
                    u8 byte, nibble;
                    ++digits;
                    byte = p[pos / 2];
                    c = (c < 0 || c >= 128 ? c : gUpperCaseTable[c]);
                    nibble = c >= 'A' ? c - 55 : c - '0';
                    if (pos % 2) {
                        byte |= nibble;
                    } else {
                        byte |= (u8)(nibble << 4);
                    }
                    p[pos++ / 2] = byte;
                    ++count;
                    c = read(source, 0, 0);
                } else {
                    ++count;
                    c = read(source, 0, 0);
                }
                break;
            case 8:
                if (!(c < 0 || c >= 128 ? 0 : gCharClasses[c] & 0x400)) {
                    hexState = 16;
                } else if (digits < limit) {
                    u8 byte, nibble;
                    byte = p[pos / 2];
                    c = (c < 0 || c >= 128 ? c : gUpperCaseTable[c]);
                    nibble = c >= 'A' ? c - 55 : c - '0';
                    if (pos % 2) {
                        byte |= nibble;
                    } else {
                        byte |= (u8)(nibble << 4);
                    }
                    p[pos++ / 2] = byte;
                    ++count;
                    c = read(source, 0, 0);
                } else {
                    ++count;
                    c = read(source, 0, 0);
                }
                break;
            case 16:
                if ((c < 0 || c >= 128 ? c : gUpperCaseTable[c]) == 'P') {
                    hexState = 32;
                    ++count;
                    c = read(source, 0, 0);
                } else {
                    state = 0x800;
                }
                break;
            case 32:
                if (c == '-') {
                    hexNegative = 1;
                } else if (c != '+') {
                    read(source, c, 1);
                    --count;
                }
                hexState = 64;
                ++count;
                c = read(source, 0, 0);
                break;
            case 64:
                if (!(c < 0 || c >= 128 ? 0 : gCharClasses[c] & 8)) {
                    state = 0x1000;
                } else if (c == '0') {
                    hexState = 128;
                    ++count;
                    c = read(source, 0, 0);
                } else {
                    hexState = 256;
                }
                break;
            case 128:
                if (c == '0') {
                    ++count;
                    c = read(source, 0, 0);
                } else {
                    hexState = 256;
                }
                break;
            case 256:
                if (!(c < 0 || c >= 128 ? 0 : gCharClasses[c] & 8)) {
                    state = 0x800;
                } else {
                    hexExp = hexExp * 10 + (c - '0');
                    if (exponent > 32767) {
                        *overflow = 1;
                    }
                    ++count;
                    c = read(source, 0, 0);
                }
                break;
            }
            break;
        }
    }

    if (state != 0x8000 ? !(state & 0xe2c) : count - 1 <= 2 || !(hexState & 0x18e)) {
        *scanned = 0;
    } else {
        *scanned = count - 1 + spaces;
    }
    read(source, c, 1);
    if (hexState == 0) {
        int i;
        u8 *end;
        if (expNegative) {
            exponent = -exponent;
        }
        i = decimal.used;
        end = decimal.digitBytes + i;
        while (i-- && *--end == '0') {
            ++adjust;
        }
        decimal.used = i + 1;
        if (!decimal.used) {
            decimal.digitBytes[decimal.used++] = '0';
        }
        exponent += adjust;
        if (exponent < -32768 || exponent > 32767) {
            *overflow = 1;
        }
        if (*overflow) {
            if (expNegative) {
                return 0.0;
            }
            return negative ? func_0205e48c(0.0, data_02093a24) : data_02093a24;
        }
        decimal.power10 = exponent;
        result = func_0205c25c(&decimal);
        if (func_0205ee74(0.0, result) && func_0205f008(result, 2.2250738585072014e-308)) {
            *overflow = 1;
        } else if (func_0205f1b0(result, 1.7976931348623157e308)) {
            *overflow = 1;
            result = data_02093a24;
        }
        if (negative && (state & 0xe2c)) {
            result = func_0205e48c(0.0, result);
        }
        return result;
    } else {
        double value;
        u32 shift, bits, offset;
        u8 carry;
        u32 biased;
        int i;
        u8 *out = (u8 *)&value;
        if (hexNegative) {
            hexExp = -hexExp;
        }
        hexExp += digits * 4;
        for (shift = 0; shift < 4 && !(mantissa[0] & (0x80 >> shift)); ++shift) {
            --hexExp;
        }
        if (++shift) {
            carry = 0;
            for (p = mantissa + 7; p >= mantissa; --p) {
                u8 byte = *p;
                *p = carry | (byte << shift);
                carry = byte >> (8 - shift);
            }
        }
        out[0] = 0;
        out[1] = 0;
        out[2] = 0;
        out[3] = 0;
        out[4] = 0;
        out[5] = 0;
        out[6] = 0;
        out[7] = 0;
        for (bits = 0, offset = 12; bits < 52; offset += 8, bits += 8) {
            u8 byte = mantissa[bits / 8];
            if (bits + 8 > 52) {
                byte &= 0xff << (52 - bits);
            }
            u32 index = offset / 8;
            u32 n = offset % 8;
            out[index] |= (u8)(byte >> n);
            out[index + 1] |= (u8)(byte << (8 - n));
        }
        biased = hexExp + 1022;
        if (biased & ~0x7ff) {
            *overflow = 1;
            return 0.0;
        }
        biased <<= 21;
        out[0] |= biased >> 25;
        out[1] |= biased >> 17;
        if (negative) {
            out[0] |= 0x80;
        }
        for (i = 0; i < 4; ++i) {
            u8 byte = out[i];
            out[i] = out[7 - i];
            out[7 - i] = byte;
        }
        return *(double *)out;
    }
}
