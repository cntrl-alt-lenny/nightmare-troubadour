#include "game/memory_clear.h"

typedef unsigned char u8;
typedef unsigned int u32;
typedef long long s64;

typedef struct { int m[3][3]; } Mtx33;
typedef struct { int m[4][3]; } Mtx43;
typedef struct { int m[4][4]; } Mtx44;

typedef struct {
    Mtx43 invPos;
    Mtx33 invNrm;
} EnvelopeMtx;

typedef struct {
    Mtx44 pos;
    Mtx33 nrm;
} CachedMtx;

typedef struct {
    u8 pad0[0x10];
    u32 envelopeOffset;
} G3dModel;

typedef struct {
    u32 unk0;
    G3dModel *model;
} G3dRenderObj;

typedef struct {
    u8 *pc;
    G3dRenderObj *renderObj;
    u8 pad8[0xc4];
    u32 nodeMixCached[2];
} G3dRenderState;

extern CachedMtx data_021aff44[];
extern u8 data_021aff84[];
extern void NNS_G3dGeFlushBuffer(void);
extern void G3_MultMtx43(const void *matrix);
extern int G3X_GetClipMtx(int *out);
extern void G3_MultMtx33(const void *matrix);
extern int G3X_GetVectorMtx(int *out);
extern void G3_LoadMtx43(void *m);

#define REG_MTX_MODE (*(volatile u32 *)0x04000440)
#define REG_MTX_STORE (*(volatile u32 *)0x0400044c)
#define REG_MTX_RESTORE (*(volatile u32 *)0x04000450)
#define REG_MTX_IDENTITY (*(volatile u32 *)0x04000454)

static inline int isBitSet(const u32 *bits, u32 n) {
    return bits[n >> 5] & (1u << (n & 31));
}

static inline void setBit(u32 *bits, u32 n) {
    bits[n >> 5] |= 1u << (n & 31);
}

static inline void addNormal(Mtx33 *sum, const Mtx33 *src, s64 weight) {
    sum->m[0][0] += (weight * src->m[0][0]) >> 12;
    sum->m[0][1] += (weight * src->m[0][1]) >> 12;
    sum->m[0][2] += (weight * src->m[0][2]) >> 12;
    sum->m[1][0] += (weight * src->m[1][0]) >> 12;
    sum->m[1][1] += (weight * src->m[1][1]) >> 12;
    sum->m[1][2] += (weight * src->m[1][2]) >> 12;
    sum->m[2][0] += (weight * src->m[2][0]) >> 12;
    sum->m[2][1] += (weight * src->m[2][1]) >> 12;
    sum->m[2][2] += (weight * src->m[2][2]) >> 12;
}

void func_0203859c(G3dRenderState *ctx) {
    G3dModel *res = ctx->renderObj->model;
    u8 *pc = ctx->pc;
    EnvelopeMtx *envelope = (EnvelopeMtx *)((u8 *)res + res->envelopeOffset);
    u32 count = pc[2];
    s64 weight = 0;
    u8 *entry = pc + 3;
    struct {
        Mtx43 pos;
        Mtx33 nrm;
    } sum;
    u32 i;
    Mtx44 *mtx;
    Mtx33 *nrm;

    MI_CpuClearFast(&sum, sizeof(sum));
    NNS_G3dGeFlushBuffer();
    REG_MTX_MODE = 0;
    REG_MTX_STORE = 1;
    REG_MTX_IDENTITY = 0;
    REG_MTX_MODE = 2;
    for (i = 0; i < count; i++) {
        u32 jointIndex = entry[1];
        int cached = isBitSet(ctx->nodeMixCached, jointIndex);

        mtx = &data_021aff44[jointIndex].pos;
        if (!cached) {
            setBit(ctx->nodeMixCached, jointIndex);
            REG_MTX_RESTORE = entry[0];
            REG_MTX_MODE = 1;
            G3_MultMtx43(&envelope[jointIndex].invPos);
        }
        if (i != 0) {
            addNormal(&sum.nrm, nrm, weight);
        }
        if (!cached) {
            while (G3X_GetClipMtx(&mtx->m[0][0]) != 0) {
            }
            REG_MTX_MODE = 2;
            G3_MultMtx33(&envelope[jointIndex].invNrm);
        }
        weight = entry[2] << 4;
        sum.pos.m[0][0] += (weight * mtx->m[0][0]) >> 12;
        sum.pos.m[0][1] += (weight * mtx->m[0][1]) >> 12;
        sum.pos.m[0][2] += (weight * mtx->m[0][2]) >> 12;
        sum.pos.m[1][0] += (weight * mtx->m[1][0]) >> 12;
        sum.pos.m[1][1] += (weight * mtx->m[1][1]) >> 12;
        sum.pos.m[1][2] += (weight * mtx->m[1][2]) >> 12;
        sum.pos.m[2][0] += (weight * mtx->m[2][0]) >> 12;
        sum.pos.m[2][1] += (weight * mtx->m[2][1]) >> 12;
        sum.pos.m[2][2] += (weight * mtx->m[2][2]) >> 12;
        sum.pos.m[3][0] += (weight * mtx->m[3][0]) >> 12;
        sum.pos.m[3][1] += (weight * mtx->m[3][1]) >> 12;
        sum.pos.m[3][2] += (weight * mtx->m[3][2]) >> 12;
        nrm = (Mtx33 *)(data_021aff84 + jointIndex * sizeof(CachedMtx));
        entry += 3;
        if (!cached) {
            while (G3X_GetVectorMtx(&nrm->m[0][0]) != 0) {
            }
        }
    }
    addNormal(&sum.nrm, nrm, weight);
    G3_LoadMtx43(&sum.nrm);
    REG_MTX_MODE = 1;
    G3_LoadMtx43(&sum.pos);
    REG_MTX_MODE = 0;
    REG_MTX_RESTORE = 1;
    REG_MTX_MODE = 2;
    REG_MTX_STORE = ctx->pc[1];
    ctx->pc += (ctx->pc[2] + 1) * 3;
}
