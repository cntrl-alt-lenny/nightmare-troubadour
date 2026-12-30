#include "game/library_objects.h"

extern void DC_StoreAll(void);
extern void NNS_G3dPlttLoad(G3dTex *tex, int beginAndEnd);

int func_ov000_021b95d8(G3dTex *tex)
{
    DC_StoreAll();
    NNS_G3dPlttLoad(tex, 1);
    return 1;
}
