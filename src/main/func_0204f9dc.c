typedef struct {
    unsigned int h[5];
    unsigned int countLo;
    unsigned int countHi;
    int unk1c;
    unsigned char buf[0x40];
    int unk60;
    int unk64;
} Sha1Ctx;

extern void func_0204f4a4(Sha1Ctx *ctx);

int func_0204f9dc(Sha1Ctx *ctx, unsigned char *digest) {
    int i;

    if (ctx == 0 || digest == 0) {
        return 1;
    }
    if (ctx->unk64 != 0) {
        return ctx->unk64;
    }
    if (ctx->unk60 == 0) {
        func_0204f4a4(ctx);
        for (i = 0; i < 0x40; i++) {
            ctx->buf[i] = 0;
        }
        ctx->countLo = 0;
        ctx->countHi = 0;
        ctx->unk60 = 1;
    }
    for (i = 0; i < 0x14; i++) {
        digest[i] = ctx->h[i >> 2] >> ((3 - (i & 3)) * 8);
    }
    return 0;
}
