#include "../game/ov000_object.h"
#include "../game/library_objects.h"
#include "../game/ov000_shared.h"

extern int func_ov000_021b7108(Ov000Texture *arg0);
extern void func_02034ae0(G3dModel *model);
extern int func_02034b48(G3dModel *model, G3dTex *tex, u32 listIndex, u32 texIndex);
extern void func_020348c4(G3dModel *model);
extern int func_0203491c(void *obj, void *arg1, int arg2, int arg3);

int func_ov000_021b6f88(void *obj, Ov000Texture *arg1, int arg2, int arg3) {
    G3dTex *unk = arg1->unk0;
    int result = 0;

    func_ov000_021b7108(arg1);
    if (obj != 0) {
        func_02034ae0(obj);
        result = func_02034b48(obj, unk, arg2, arg3);
        if (unk->plttFlags & 1) {
            func_020348c4(obj);
            result = func_0203491c(obj, unk, arg2, arg3);
        }
    }
    return result;
}
