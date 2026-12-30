#include <nitro/io.h>
#include "../game/object3d.h"
#include "../game/display_load.h"
#include "../game/runtime_math.h"

typedef long long s64;
typedef unsigned long long u64;
extern s64 _ll_sdiv(s64 numerator, s64 denominator);

void G3i_OrthoW_(int top, int bottom, int left, int right, int nearz, int farz, int scale, int load,
    int *out) {
    s64 x, y, z;
    int a, b, c;
    volatile int *port;

    FX_InvAsync(right - left);
    if (load) {
        REG_MTX_MODE = 0;
        port = &REG_MTX_LOAD_4X4;
    }
    if (out) {
        out[1] = 0;
        out[2] = 0;
        out[3] = 0;
        out[4] = 0;
        out[6] = 0;
        out[7] = 0;
        out[8] = 0;
        out[9] = 0;
        out[11] = 0;
        out[15] = scale;
    }
    x = FX_GetDivResultFx64c();
    REG_DIV_NUMER = 0x100000000000ULL;
    REG_DIV_DENOM = (unsigned int)(top - bottom);
    if (scale != 0x1000) {
        x = _ll_sdiv(x * scale, 0x1000);
    }
    a = ((x * 8192) + 0x80000000LL) >> 32;
    if (load) {
        *port = a;
        *port = 0;
        *port = 0;
        *port = 0;
        *port = 0;
    }
    if (out) {
        out[0] = a;
    }
    y = FX_GetDivResultFx64c();
    REG_DIV_NUMER = 0x100000000000ULL;
    REG_DIV_DENOM = (unsigned int)(nearz - farz);
    if (scale != 0x1000) {
        y = _ll_sdiv(y * scale, 0x1000);
    }
    b = ((y * 8192) + 0x80000000LL) >> 32;
    if (load) {
        *port = b;
        *port = 0;
        *port = 0;
        *port = 0;
        *port = 0;
    }
    if (out) {
        out[5] = b;
    }
    z = FX_GetDivResultFx64c();
    if (scale != 0x1000) {
        z = _ll_sdiv(z * scale, 0x1000);
    }
    c = ((z * 8192) + 0x80000000LL) >> 32;
    if (load) {
        *port = c;
        *port = 0;
    }
    if (out) {
        out[10] = c;
    }
    a = (x * -(right + left) + 0x80000000LL) >> 32;
    b = (y * -(top + bottom) + 0x80000000LL) >> 32;
    c = (z * (farz + nearz) + 0x80000000LL) >> 32;
    if (load) {
        *port = a;
        *port = b;
        *port = c;
        *port = scale;
    }
    if (out) {
        out[12] = a;
        out[13] = b;
        out[14] = c;
    }
}
