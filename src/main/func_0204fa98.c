typedef struct {
    unsigned int h[5];
    unsigned int countLo;
    unsigned int countHi;
    unsigned int unk1c;
    char pad20[0x40];
    int unk60;
    int unk64;
} Sha1Ctx;

int func_0204fa98(Sha1Ctx *ctx) {
    if (ctx == 0) {
        return 1;
    }
    ctx->countLo = 0;
    ctx->countHi = 0;
    ctx->unk1c = 0;
    ctx->h[0] = 0x67452301;
    ctx->h[1] = 0xefcdab89;
    ctx->h[2] = 0x98badcfe;
    ctx->h[3] = 0x10325476;
    ctx->h[4] = 0xc3d2e1f0;
    ctx->unk60 = 0;
    ctx->unk64 = 0;
    return 0;
}
