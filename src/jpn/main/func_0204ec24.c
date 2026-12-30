#include "../game/digest_state.h"
extern void func_0204e924(Sha1Ctx *ctx);

int func_0204ec24(Sha1Ctx *ctx, const unsigned char *data, unsigned int len) {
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
            func_0204e924(ctx);
        }
        data++;
    }
    return 0;
}
