#include "nitro/fx_mtx.h"

extern const short gSinCosTable[];
extern void MTX_Identity33_(MtxFx33 *mtx);
extern void func_02042168(MtxFx33 *, int, int);
extern void func_02042184(MtxFx33 *, int, int);
extern void func_020421a0(MtxFx33 *, int, int);

void func_ov000_021b9c94(MtxFx33 *m, int *v)
{
    int i;
    MTX_Identity33_(m);
    i = (v[0] >> 4) * 2;
    func_02042168(m, gSinCosTable[i], gSinCosTable[i + 1]);
    i = (v[1] >> 4) * 2;
    func_02042184(m, gSinCosTable[i], gSinCosTable[i + 1]);
    i = (v[2] >> 4) * 2;
    func_020421a0(m, gSinCosTable[i], gSinCosTable[i + 1]);
}
