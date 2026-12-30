#include "../game/base_ten.h"
extern unsigned long long func_0205f048(unsigned long long value, unsigned long long divisor);

void func_0205cac4(BaseTen *out, unsigned long long value) {
    unsigned char *first;
    unsigned char *last;
    unsigned char swap;

    out->negative = 0;
    out->used = 0;
    while (value != 0) {
        unsigned char i = out->used++;

        out->digitBytes[i] = func_0205f048(value, 10);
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
