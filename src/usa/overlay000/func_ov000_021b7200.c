#include "../game/library_objects.h"
#include "../game/ov000_object.h"
#include "../game/ov000_shared.h"

extern int func_ov000_021b72ac(G3dTex **arg0, u32 *texKey, u32 *tex4x4Key, u32 *plttKey);
extern void NNS_G3dTexSetTexKey(G3dTex *tex, int texKey, int tex4x4Key);
extern void NNS_G3dPlttSetPlttKey(void *tex, int key);

int func_ov000_021b7200(Ov000Texture *arg0)
{
    int texKey;
    int tex4x4Key;
    int plttKey;
    G3dTex *tex;

    if (func_ov000_021b72ac((G3dTex **)arg0, (u32 *)&texKey, (u32 *)&tex4x4Key, (u32 *)&plttKey) == 0)
        return 0;
    tex = arg0->unk0;
    if (tex4x4Key != 0 || texKey != 0) {
        NNS_G3dTexSetTexKey(tex, texKey, tex4x4Key);
        func_ov000_021b8708(func_ov000_021b7550, tex);
    }
    if (plttKey != 0) {
        NNS_G3dPlttSetPlttKey(tex, plttKey);
        func_ov000_021b8708(func_ov000_021b752c, tex);
    }
    func_ov000_021b8708(func_ov000_021b7480, arg0);
    return 1;
}
