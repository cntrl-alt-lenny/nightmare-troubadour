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

void func_0204f4a4(Sha1Ctx *ctx) {
    if (ctx->unk1c > 0x37) {
        ctx->buf[ctx->unk1c++] = 0x80;
        while (ctx->unk1c < 0x40) {
            ctx->buf[ctx->unk1c++] = 0;
        }
        func_0204f5f0(ctx);
        while (ctx->unk1c < 0x38) {
            ctx->buf[ctx->unk1c++] = 0;
        }
    } else {
        ctx->buf[ctx->unk1c++] = 0x80;
        while (ctx->unk1c < 0x38) {
            ctx->buf[ctx->unk1c++] = 0;
        }
    }
    ctx->buf[0x38] = ctx->countHi >> 24;
    ctx->buf[0x39] = ctx->countHi >> 16;
    ctx->buf[0x3a] = ctx->countHi >> 8;
    ctx->buf[0x3b] = ctx->countHi;
    ctx->buf[0x3c] = ctx->countLo >> 24;
    ctx->buf[0x3d] = ctx->countLo >> 16;
    ctx->buf[0x3e] = ctx->countLo >> 8;
    ctx->buf[0x3f] = ctx->countLo;
    func_0204f5f0(ctx);
}
