#include "../game/library_objects.h"
#include "../game/object3d.h"
#include <nitro/g3.h>
#include <nitro/mi.h>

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

extern CachedMtx data_021ad9dc[];
extern u8 data_021ada1c[];
extern void NNS_G3dGeFlushBuffer(void);
extern void G3_MultMtx43(const void *matrix);
extern void G3_MultMtx33(const void *matrix);
extern int G3X_GetVectorMtx(int *out);

#define REG_MTX_RESTORE (*(volatile u32 *)0x04000450)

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

void func_02036410(G3dRenderState *ctx) {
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
        int cached = isBitSet(ctx->unkcc, jointIndex);

        mtx = &data_021ad9dc[jointIndex].pos;
        if (!cached) {
            setBit(ctx->unkcc, jointIndex);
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
        nrm = (Mtx33 *)(data_021ada1c + jointIndex * sizeof(CachedMtx));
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
