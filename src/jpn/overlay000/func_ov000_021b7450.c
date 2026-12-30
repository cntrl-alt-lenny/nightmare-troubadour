#include "../game/library_objects.h"
#include "../game/ov000_object.h"

extern void DC_StoreAll(void);
extern void NNS_G3dTexLoad(G3dTex *tex, int beginAndEnd);

int func_ov000_021b7450(void *context) {
    G3dTex *tex = context;
    DC_StoreAll();
    NNS_G3dTexLoad(tex, 1);
    return 1;
}
