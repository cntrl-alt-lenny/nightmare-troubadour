typedef int fx32;
typedef unsigned int u32;
typedef long long s64;
typedef unsigned long long u64;

typedef struct Mtx44 {
    fx32 m[4][4];
} Mtx44;

#define REG_DIV_NUMER (*(volatile u64 *)0x04000290)
#define REG_DIV_DENOM (*(volatile u64 *)0x04000298)
#define REG_MTX_MODE (*(volatile u32 *)0x04000440)
#define REG_MTX_LOAD_4x4 ((volatile u32 *)0x04000458)

extern void FX_InvAsync(unsigned int x);
extern long long FX_GetDivResultFx64c(void);

static inline void InvAsyncInline(fx32 denom) {
    REG_DIV_NUMER = (u64)0x1000 << 32;
    REG_DIV_DENOM = (u32)denom;
}

static inline fx32 Mul(fx32 a, fx32 b) {
    return (fx32)(((s64)a * b + 0x800) >> 12);
}

static inline fx32 Mul64(s64 a, fx32 b) {
    return (fx32)((a * b + 0x80000000LL) >> 32);
}

void func_02045b40(fx32 t, fx32 b, fx32 l, fx32 r, fx32 n, fx32 f, fx32 scaleW, int draw, Mtx44 *mtx) {
    s64 invX;
    s64 invY;
    s64 invZ;
    fx32 n2;
    volatile u32 *p;

    FX_InvAsync(r - l);
    if (draw) {
        REG_MTX_MODE = 0;
        p = REG_MTX_LOAD_4x4;
    }
    if (mtx) {
        mtx->m[0][1] = 0;
        mtx->m[0][2] = 0;
        mtx->m[0][3] = 0;
        mtx->m[1][0] = 0;
        mtx->m[1][2] = 0;
        mtx->m[1][3] = 0;
        mtx->m[2][3] = -scaleW;
        mtx->m[3][0] = 0;
        mtx->m[3][1] = 0;
        mtx->m[3][3] = 0;
    }
    n2 = n * 2;
    invX = FX_GetDivResultFx64c();
    InvAsyncInline(t - b);
    if (scaleW != 0x1000) {
        invX = invX * scaleW / 0x1000;
    }
    {
        fx32 m00 = Mul64(invX, n2);

        if (draw) {
            *p = m00;
            *p = 0;
            *p = 0;
            *p = 0;
        }
        if (mtx) {
            mtx->m[0][0] = m00;
        }
    }
    invY = FX_GetDivResultFx64c();
    InvAsyncInline(n - f);
    if (scaleW != 0x1000) {
        invY = invY * scaleW / 0x1000;
    }
    {
        fx32 m11 = Mul64(invY, n2);

        if (draw) {
            *p = 0;
            *p = m11;
            *p = 0;
            *p = 0;
        }
        if (mtx) {
            mtx->m[1][1] = m11;
        }
    }
    {
        fx32 m20 = Mul64(invX, r + l);
        fx32 m21 = Mul64(invY, t + b);

        if (draw) {
            *p = m20;
            *p = m21;
        }
        if (mtx) {
            mtx->m[2][0] = m20;
            mtx->m[2][1] = m21;
        }
    }
    invZ = FX_GetDivResultFx64c();
    if (scaleW != 0x1000) {
        invZ = invZ * scaleW / 0x1000;
    }
    {
        fx32 m22 = Mul64(invZ, f + n);
        fx32 m32 = Mul64(invZ, Mul(n2, f));

        if (draw) {
            *p = m22;
            *p = -scaleW;
            *p = 0;
            *p = 0;
            *p = m32;
            *p = 0;
        }
        if (mtx) {
            mtx->m[2][2] = m22;
            mtx->m[3][2] = m32;
        }
    }
}
