#include "../game/ov003_shared.h"

extern int func_ov003_021b6c34(void *arg0, int arg1, int arg2, int arg3, int *arg4, int *arg5, int *arg6);

int func_ov003_021b6d54(Ov003_021b8e4c *arg0, int arg1, int arg2, int arg3) {
    arg0->unk4 = arg1 << 12;
    arg0->unk8 = arg2 << 12;
    arg0->unkC = arg3 << 12;
    func_ov003_021b6c34(arg0, arg0->unk4, arg0->unk8, arg0->unkC,
                        &arg0->unk10, &arg0->unk14, &arg0->unk18);
    return 1;
}
