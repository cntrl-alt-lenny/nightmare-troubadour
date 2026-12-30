/*
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunSoft, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 *
 * Adapted from fdlibm s_frexp.c to match the game.
 */
extern double func_0205d298(double a, double b);

double func_0205b1c0(double x, int *exponent) {
    int hx, ix, lx;

    hx = ((int *)&x)[1];
    ix = hx & 0x7fffffff;
    lx = ((int *)&x)[0];
    *exponent = 0;
    if (ix >= 0x7ff00000 || (ix | lx) == 0) {
        return x;
    }
    if (ix < 0x100000) {
        x = func_0205d298(x, 18014398509481984.0);
        hx = ((int *)&x)[1];
        ix = hx & 0x7fffffff;
        *exponent = -54;
    }
    *exponent += (ix >> 20) - 1022;
    hx = (hx & 0x800fffff) | 0x3fe00000;
    ((int *)&x)[1] = hx;
    return x;
}
