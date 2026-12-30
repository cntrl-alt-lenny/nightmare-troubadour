typedef struct BaseTen {
    signed char negative;
    unsigned char unk01;
    short power10;
    unsigned char used;
    unsigned char digitBytes[32];
} BaseTen;

extern void __dorounddecup(BaseTen *number, int count);

void __str2dec(BaseTen *out, const unsigned char *text, int power10) {
    int i;
    unsigned char next;

    out->power10 = power10;
    out->negative = 0;
    for (i = 0; i < 32 && *text != 0; i++) {
        out->digitBytes[i] = *text++ - '0';
    }
    out->used = i;
    if (*text == 0 || *text < 5) {
        return;
    }
    if (*text <= 5) {
        next = text[1];
        text++;
        while (next != 0) {
            if (next != '0') {
                goto roundUp;
            }
            next = *++text;
        }
        if ((out->digitBytes[i - 1] & 1) == 0) {
            return;
        }
    }
roundUp: /* Round up here for a non-zero tail or a tie with an odd last digit. */
    __dorounddecup(out, out->used);
}
