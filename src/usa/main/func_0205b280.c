/*
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunSoft, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 *
 * Adapted from fdlibm s_scalbn.c to match the game.
 */
extern int func_0205e210(double a, double b);
extern double func_0205d298(double a, double b);
extern double func_0205cd74(double a, double b);
extern double Runtime_CopyDoubleSign(double magnitude, double sign);

static inline int classify(double x) {
    switch (((int *)&x)[1] & 0x7ff00000) {
    case 0x7ff00000:
        if ((((int *)&x)[1] & 0xfffff) || ((int *)&x)[0]) {
            return 1;
        }
        return 2;
    case 0:
        if ((((int *)&x)[1] & 0xfffff) || ((int *)&x)[0]) {
            return 5;
        }
        return 3;
    }
    return 4;
}

double func_0205b280(double x, int n) {
    double original = x;
    int k;
    int hx;
    int lx;

    if (classify(original) <= 2 || func_0205e210(0.0, original)) {
        return original;
    }
    hx = ((int *)&x)[1];
    lx = ((int *)&x)[0];
    k = (hx & 0x7ff00000) >> 20;
    if (k == 0) {
        if ((lx | (hx & 0x7fffffff)) == 0) {
            return original;
        }
        x = func_0205d298(x, 18014398509481984.0);
        hx = ((int *)&x)[1];
        k = ((hx & 0x7ff00000) >> 20) - 54;
        if (n < -50000) {
            return func_0205d298(1.0e-300, x);
        }
    }
    if (k == 0x7ff) {
        return func_0205cd74(x, x);
    }
    k = k + n;
    if (k > 0x7fe) {
        return func_0205d298(1.0e300, Runtime_CopyDoubleSign(1.0e300, x));
    }
    if (k > 0) {
        ((int *)&x)[1] = (hx & 0x800fffff) | (k << 20);
        return x;
    }
    if (k <= -54) {
        if (n > 50000) {
            return func_0205d298(1.0e300, Runtime_CopyDoubleSign(1.0e300, x));
        }
        return func_0205d298(1.0e-300, Runtime_CopyDoubleSign(1.0e-300, x));
    }
    ((int *)&x)[1] = (hx & 0x800fffff) | ((k + 54) << 20);
    return func_0205d298(5.55111512312578270212e-17, x);
}
