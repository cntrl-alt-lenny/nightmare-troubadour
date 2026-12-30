extern int Fx_Divide(int numerator, int denominator);

void func_ov000_021bffa0(int r, int g, int b, int *h, int *s, int *v) {
    int max, min, delta;

    max = r >= g ? r : g;
    if (b > max) {
        max = b;
    }
    min = r <= g ? r : g;
    if (b < min) {
        min = b;
    }
    *v = max / 255;
    delta = max - min;
    if (max == 0) {
        *s = 0;
    } else {
        *s = Fx_Divide(delta, max);
    }
    if (*s == 0) {
        *s = 0;
        *h = 0;
    }
    if (r == max) {
        if (delta == 0) {
            *h = 0;
        } else {
            *h = Fx_Divide(g - b, delta);
        }
    } else if (g == max) {
        if (delta == 0) {
            *h = 0x2000;
        } else {
            *h = Fx_Divide(b - r, delta) + 0x2000;
        }
    } else if (b == max) {
        if (delta == 0) {
            *h = 0x4000;
        } else {
            *h = Fx_Divide(r - g, delta) + 0x4000;
        }
    }
    *h *= 60;
    if (*h < 0) {
        *h += 0x168000;
    }
}
