#include "../game/ov015_shared.h"

typedef short s16;
typedef long long s64;

#define F32_TO_FX32(x) (func_0205eb54(func_0205ec18(4096.0f, (x))))
#define FX_DEG_TO_IDX(deg) ((u16)(((s64)(deg) * 0xb60b60b60bLL + 0x80000000000LL) >> 44))

extern Ov015State data_ov015_02282348;

extern float func_0205ec18(float a, float b);
extern float func_0205ee04(float a, float b);
extern int func_0205eb54(float x);
extern void func_ov000_021b6a74(int, int, int);
extern void func_ov000_021b6524(int, int, int);
extern void func_ov000_021b6570(int arg0, int arg1, int arg2);

void func_ov015_0227ba20(void) {
    Ov015_022697c4 *entry = &data_ov015_02280670[data_ov015_02282348.unk494_0];
    int x;
    int y;
    int z;

    func_ov000_021b6a74(0, 0xa000, 0x10000);
    func_ov000_021b6524(0, 0xae65, 0);
    x = F32_TO_FX32(entry->unkC);
    y = F32_TO_FX32(func_0205ee04(0.0f, entry->unk10));
    z = F32_TO_FX32(entry->unk14);
    func_ov000_021b6570((s16)FX_DEG_TO_IDX(x), (s16)FX_DEG_TO_IDX(y), (s16)FX_DEG_TO_IDX(z));
}
