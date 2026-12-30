typedef struct BaseTen {
    signed char negative;
    unsigned char unk01;
    short power10;
    unsigned char used;
    unsigned char digitBytes[32];
} BaseTen;

extern unsigned long long func_0205fd74(unsigned long long value, unsigned long long divisor);

void func_0205d7f0(BaseTen *out, unsigned long long value) {
    unsigned char *first;
    unsigned char *last;
    unsigned char swap;

    out->negative = 0;
    out->used = 0;
    while (value != 0) {
        unsigned char i = out->used++;

        out->digitBytes[i] = func_0205fd74(value, 10);
        value = value / 10;
    }
    first = out->digitBytes;
    last = first + out->used - 1;
    while (first < last) {
        swap = *first;
        *first = *last;
        *last = swap;
        first++;
        last--;
    }
    out->power10 = out->used - 1;
}
