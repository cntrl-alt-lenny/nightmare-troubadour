extern int Fx_Divide(int numerator, int denominator);

int func_ov003_021b6c34(void *unused, int r, int g, int b, int *h, int *s, int *v) {
    int max;
    int min;
    int delta;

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
        *h = Fx_Divide(g - b, delta);
    } else if (g == max) {
        *h = Fx_Divide(b - r, delta) + 0x2000;
    } else if (b == max) {
        *h = Fx_Divide(r - g, delta) + 0x4000;
    }
    *h *= 60;
    if (*h < 0) {
        *h += 0x168000;
    }
    return 1;
}
