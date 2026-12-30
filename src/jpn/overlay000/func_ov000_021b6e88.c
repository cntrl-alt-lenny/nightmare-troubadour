#include "../game/ov000_object.h"
#include "../game/library_objects.h"
#include "../game/ov000_shared.h"

extern int func_ov000_021b7008(Ov000Texture *arg0);
extern void func_02034aa0(G3dModel *model);
extern int func_02034b08(G3dModel *model, G3dTex *tex, u32 listIndex, u32 texIndex);
extern void func_02034884(G3dModel *model);
extern int func_020348dc(void *obj, void *arg1, int arg2, int arg3);

int func_ov000_021b6e88(void *obj, Ov000Texture *arg1, int arg2, int arg3) {
    G3dTex *unk = arg1->unk0;
    int result = 0;

    func_ov000_021b7008(arg1);
    if (obj != 0) {
        func_02034aa0(obj);
        result = func_02034b08(obj, unk, arg2, arg3);
        if (unk->plttFlags & 1) {
            func_02034884(obj);
            result = func_020348dc(obj, unk, arg2, arg3);
        }
    }
    return result;
}
