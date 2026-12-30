#include "../game/library_objects.h"
#include "../game/ov000_object.h"

extern void DC_StoreAll(void);
extern void NNS_G3dPlttLoad(G3dTex *tex, int beginAndEnd);

int func_ov000_021b752c(void *context) {
    G3dTex *tex = context;
    DC_StoreAll();
    NNS_G3dPlttLoad(tex, 1);
    return 1;
}
