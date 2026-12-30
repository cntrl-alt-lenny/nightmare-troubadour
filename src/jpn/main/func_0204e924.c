#include "../game/digest_state.h"
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 k[4];
} Sha1Constants;

extern int data_021b2bc4;
extern const Sha1Constants data_020920ec;

#define ROTL(x, n) (((x) << (n)) | ((x) >> (32 - (n))))

void func_0204e924(Sha1Ctx *ctx) {
    Sha1Constants k = data_020920ec;
    int i;
    u32 t;
    u32 w[80];
    u32 a, b, c, d, e;
    u32 saved0, saved1;
    u32 *words = (u32 *)ctx->buf;

    if (data_021b2bc4) {
        saved0 = words[6];
        saved1 = words[14];
        words[6] = 0;
        words[14] = 0;
    }
    for (i = 0; i < 16; i++) {
        w[i] = ctx->buf[i * 4] << 24;
        w[i] |= ctx->buf[i * 4 + 1] << 16;
        w[i] |= ctx->buf[i * 4 + 2] << 8;
        w[i] |= ctx->buf[i * 4 + 3];
    }
    for (i = 16; i < 80; i++) {
        t = w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16];
        w[i] = ROTL(t, 1);
    }
    a = ctx->h[0];
    b = ctx->h[1];
    c = ctx->h[2];
    d = ctx->h[3];
    e = ctx->h[4];
    for (i = 0; i < 20; i++) {
        t = ROTL(a, 5) + ((b & c) | (~b & d)) + e + w[i] + k.k[0];
        e = d;
        d = c;
        c = ROTL(b, 30);
        b = a;
        a = t;
    }
    for (i = 20; i < 40; i++) {
        t = ROTL(a, 5) + (b ^ c ^ d) + e + w[i] + k.k[1];
        e = d;
        d = c;
        c = ROTL(b, 30);
        b = a;
        a = t;
    }
    for (i = 40; i < 60; i++) {
        t = ROTL(a, 5) + ((c & d) | (b & (c | d))) + e + w[i] + k.k[2];
        e = d;
        d = c;
        c = ROTL(b, 30);
        b = a;
        a = t;
    }
    for (i = 60; i < 80; i++) {
        t = ROTL(a, 5) + (b ^ c ^ d) + e + w[i] + k.k[3];
        e = d;
        d = c;
        c = ROTL(b, 30);
        b = a;
        a = t;
    }
    ctx->h[0] += a;
    ctx->h[1] += b;
    ctx->h[2] += c;
    ctx->h[3] += d;
    ctx->h[4] += e;
    ctx->unk1c = 0;
    if (data_021b2bc4) {
        words[6] = saved0;
        words[14] = saved1;
    }
}
