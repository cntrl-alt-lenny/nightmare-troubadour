typedef int fx32;
typedef long long fx64;

static inline fx32 FX_Mul(fx32 a, fx32 b) {
    return (fx32)(((fx64)a * b + 0x800) >> 12);
}

int func_ov003_021b68a4(void *unused, int *r, int *g, int *b, int h, int s, int v) {
    int sector;
    int f;
    int p;
    int q;
    int t;

    if (s < 0) {
        s = 0;
    }
    if (s > 0x1000) {
        s = 0x1000;
    }
    if (v < 0) {
        v = 0;
    }
    if (v > 0x1000) {
        v = 0x1000;
    }
    h %= 0x168000;
    if (h < 0) {
        h += 0x168000;
    }
    h /= 60;
    f = h & 0xfff;
    sector = (h & 0x7ffff000) >> 12;
    p = FX_Mul(v, 0x1000 - s) << 8;
    q = FX_Mul(v, 0x1000 - FX_Mul(s, f)) << 8;
    t = FX_Mul(v, 0x1000 - FX_Mul(s, 0x1000 - f)) << 8;
    switch (sector) {
    case 0:
        *r = v * 0xff;
        *g = t;
        *b = p;
        break;
    case 1:
        *r = q;
        *g = v * 0xff;
        *b = p;
        break;
    case 2:
        *r = p;
        *g = v * 0xff;
        *b = t;
        break;
    case 3:
        *r = p;
        *g = q;
        *b = v * 0xff;
        break;
    case 4:
        *r = t;
        *g = p;
        *b = v * 0xff;
        break;
    case 5:
        *r = v * 0xff;
        *g = p;
        *b = q;
        break;
    }
    return 1;
}
