#include "../game/digest_state.h"
extern void func_0204e924(Sha1Ctx *ctx);

void func_0204e7d8(Sha1Ctx *ctx) {
    if (ctx->unk1c > 0x37) {
        ctx->buf[ctx->unk1c++] = 0x80;
        while (ctx->unk1c < 0x40) {
            ctx->buf[ctx->unk1c++] = 0;
        }
        func_0204e924(ctx);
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
    func_0204e924(ctx);
}
