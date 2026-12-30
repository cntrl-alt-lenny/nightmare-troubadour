#include <nitro/io.h>
/* The two operand pointers must stay separate to preserve the generated stores. */
void FX_DivAsync(int numerator, int denominator) {
    REG_DIVCNT = 1;
    {
        volatile int *p = &REG_DIV_NUMER_L;
        p[0] = 0;
        p[1] = numerator;
    }
    {
        volatile int *q = &REG_DIV_DENOM_L;
        q[0] = denominator;
        q[1] = 0;
    }
}
