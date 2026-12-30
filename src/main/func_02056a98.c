typedef struct {
    unsigned char unk0;
    unsigned char pad1;
    short unk2;
    unsigned char unk4;
    unsigned char unk5[32];
} BaseTen;

void func_02056a98(BaseTen *d, int n) {
    unsigned char *p;
    unsigned char *end;
    unsigned char digit;
    int carry;

    if (n < 0) {
    resetToZero: /* Negative precision and rounding away the last digit share this zero result. */
        d->unk2 = 0;
        d->unk4 = 1;
        d->unk5[0] = '0';
        return;
    }
    if (n >= d->unk4) {
        return;
    }
    end = d->unk5;
    p = end + n + 1;
    digit = *--p - '0';
    if (digit == 5) {
        end += d->unk4;
        do {
            --end;
            if (end <= p) {
                break;
            }
        } while (*end == '0');
        if (end == p) {
            carry = p[-1] & 1;
        } else {
            carry = 1;
        }
    } else {
        carry = digit > 5;
    }
    while (n != 0) {
        digit = *--p - '0' + carry;
        carry = digit > 9;
        if (carry || digit == 0) {
            --n;
        } else {
            *p = digit + '0';
            break;
        }
    }
    if (carry) {
        ++d->unk2;
        d->unk4 = 1;
        d->unk5[0] = '1';
    } else if (n == 0) {
        goto resetToZero;
    } else {
        d->unk4 = n;
    }
}
