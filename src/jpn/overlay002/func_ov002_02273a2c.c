#include "../game/ov000_shared.h"

typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;

typedef struct {
    float *unk0;
    float *unk4;
    int unk8;
} Struct_ov002_0225edec;

extern Struct_ov002_0225edec data_ov002_02273c2c;

extern int func_ov000_021b6518(void);
extern void func_ov000_021b64bc(int arg0, int arg1, int arg2);
extern float func_0205ebd8(float a, float b);
extern int func_0205eb14(float x);
extern float func_0205edc4(float a, float b);

#define FX32(x) func_0205eb14(func_0205ebd8(4096.0f, (x)))
#define DEG_TO_IDX(deg) ((u16)((0xB60B60B60BLL * (deg) + 0x80000000000LL) >> 44))

int func_ov002_02273a2c(u16 *timer)
{
    float *pos = data_ov002_02273c2c.unk0;
    float *rot = data_ov002_02273c2c.unk4;
    int count = data_ov002_02273c2c.unk8;
    int frame;
    u32 yIndex;
    u32 zIndex;
    int x;
    int y;
    int z;

    if (*timer == 0xffff) {
        *timer = (u16)count - 1;
    }
    frame = count - *timer;
    if (func_ov000_021b6518() == 1) {
        frame = *timer;
    }
    (*timer)--;

    yIndex = frame;
    yIndex += count;
    zIndex = count * 2;
    x =FX32(rot[frame]);
    y = FX32(func_0205edc4(0.0f, rot[yIndex]));
    z = FX32(rot[zIndex]);
    func_ov000_021b64bc((s16)DEG_TO_IDX(x), (s16)DEG_TO_IDX(y), (s16)DEG_TO_IDX(z));

    data_ov000_0226f5a0.position.x = FX32(pos[frame]);
    data_ov000_0226f5a0.position.y = FX32(pos[yIndex]);
    zIndex = frame + count * 2;
    data_ov000_0226f5a0.position.z = FX32(pos[zIndex]);
    return 0;
}
