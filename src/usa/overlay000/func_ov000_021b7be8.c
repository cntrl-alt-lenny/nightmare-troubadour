#include "../game/angle_tables.h"
#include <nitro/fx_mtx.h>

extern void MTX_Identity33_(struct MtxFx33 *mtx);
extern void func_02041500(struct MtxFx33 *mtx, int sine, int cosine);
extern void func_0204151c(struct MtxFx33 *mtx, int sine, int cosine);
extern void func_02041538(struct MtxFx33 *mtx, int sine, int cosine);

void func_ov000_021b7be8(struct MtxFx33 *m, int *v)
{
    int i;
    MTX_Identity33_(m);
    i = (v[0] >> 4) * 2;
    func_02041500(m, gSinCosTable[i], gSinCosTable[i + 1]);
    i = (v[1] >> 4) * 2;
    func_0204151c(m, gSinCosTable[i], gSinCosTable[i + 1]);
    i = (v[2] >> 4) * 2;
    func_02041538(m, gSinCosTable[i], gSinCosTable[i + 1]);
}
