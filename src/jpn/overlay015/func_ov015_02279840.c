#include "../game/ov015_shared.h"

typedef short s16;
typedef long long s64;

#define F32_TO_FX32(x) (func_0205eb14(func_0205ebd8(4096.0f, (x))))
#define FX_DEG_TO_IDX(deg) ((u16)(((s64)(deg) * 0xb60b60b60bLL + 0x80000000000LL) >> 44))

extern Ov015State data_ov015_02280108;

extern float func_0205ebd8(float a, float b);
extern float func_0205edc4(float a, float b);
extern int func_0205eb14(float x);
extern void func_ov000_021b6974(int, int, int);
extern void func_ov000_021b6424(int, int, int);
extern void func_ov000_021b6470(int arg0, int arg1, int arg2);

void func_ov015_02279840(void) {
    Ov015_022697c4 *entry = &data_ov015_0227e42c[data_ov015_02280108.unk494_0];
    int x;
    int y;
    int z;

    func_ov000_021b6974(0, 0xa000, 0x10000);
    func_ov000_021b6424(0, 0xae65, 0);
    x = F32_TO_FX32(entry->unkC);
    y = F32_TO_FX32(func_0205edc4(0.0f, entry->unk10));
    z = F32_TO_FX32(entry->unk14);
    func_ov000_021b6470((s16)FX_DEG_TO_IDX(x), (s16)FX_DEG_TO_IDX(y), (s16)FX_DEG_TO_IDX(z));
}
