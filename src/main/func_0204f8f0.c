typedef struct {
    unsigned int h[5];
    unsigned int countLo;
    unsigned int countHi;
    int unk1c;
    unsigned char buf[0x40];
    int unk60;
    int unk64;
} Sha1Ctx;

extern void func_0204f5f0(Sha1Ctx *ctx);

int func_0204f8f0(Sha1Ctx *ctx, const unsigned char *data, unsigned int len) {
    if (len == 0) {
        return 0;
    }
    if (ctx == 0 || data == 0) {
        return 1;
    }
    if (ctx->unk60 != 0) {
        ctx->unk64 = 3;
        return 3;
    }
    if (ctx->unk64 != 0) {
        return ctx->unk64;
    }
    while (len-- != 0 && ctx->unk64 == 0) {
        ctx->buf[ctx->unk1c++] = *data;
        ctx->countLo += 8;
        if (ctx->countLo == 0) {
            ctx->countHi++;
            if (ctx->countHi == 0) {
                ctx->unk64 = 1;
            }
        }
        if (ctx->unk1c == 0x40) {
            func_0204f5f0(ctx);
        }
        data++;
    }
    return 0;
}
