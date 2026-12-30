#include "../game/ov016_shared.h"

typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef long long s64;

typedef struct {
    float x;
    float y;
    float z;
} Vec3f;

typedef struct {
    Vec3f unk0;
    Vec3f unkc;
} UnkOv016Camera;

#define F32_TO_FX32(x) (func_0205eb14(func_0205ebd8(4096.0f, (x))))
#define FX_DEG_TO_IDX(deg) ((u16)(((s64)(deg) * 0xb60b60b60bLL + 0x80000000000LL) >> 44))

extern UnkOv016Camera data_ov016_02277d40[];
extern float func_0205ebd8(float a, float b);
extern float func_0205edc4(float a, float b);
extern int func_0205eb14(float x);
extern void func_ov000_021b6974(int, int, int);
extern void func_ov000_021b6424(int, int, int);
extern void func_ov000_021b6470(int arg0, int arg1, int arg2);
extern void func_ov000_021b6a60(void (*value)(unsigned short *));

void func_ov016_022762f0(void) {
    int index = data_ov016_0227dec0.unk898_0;
    Ov016Record *record = &data_ov016_02277d70[index];

    func_ov000_021b6974(0, 0xa000, 0x10000);
    if (index <= 1) {
        UnkOv016Camera *camera = &data_ov016_02277d40[index];
        int x;
        int y;
        int z;

        func_ov000_021b6424(F32_TO_FX32(camera->unk0.x), F32_TO_FX32(camera->unk0.y), F32_TO_FX32(camera->unk0.z));
        x = F32_TO_FX32(camera->unkc.x);
        y = F32_TO_FX32(func_0205edc4(0.0f, camera->unkc.y));
        z = F32_TO_FX32(camera->unkc.z);
        func_ov000_021b6470((s16)FX_DEG_TO_IDX(x), (s16)FX_DEG_TO_IDX(y), (s16)FX_DEG_TO_IDX(z));
    }
    func_ov000_021b6a60(record->unkf0);
}
