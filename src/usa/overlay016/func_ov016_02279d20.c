#include "../game/ov000_shared.h"

typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;

typedef struct {
    float *unk0;
    char pad4[8];
} FloatPtrEntry;

typedef struct {
    int unk0;
    char pad4[8];
} CountEntry;

extern FloatPtrEntry data_ov016_0227ec20[];
extern FloatPtrEntry data_ov016_0227ec24[];
extern CountEntry data_ov016_0227ec28[];

extern int func_ov016_02278cb0(void);
extern int func_ov000_021b6618(void);
extern void func_ov000_021b65bc(int arg0, int arg1, int arg2);
extern float func_0205ec18(float a, float b);
extern int func_0205eb54(float x);
extern float func_0205ee04(float a, float b);

#define FX32(x) func_0205eb54(func_0205ec18(4096.0f, (x)))
#define DEG_TO_IDX(deg) ((u16)((0xB60B60B60BLL * (deg) + 0x80000000000LL) >> 44))

int func_ov016_02279d20(u16 *timer)
{
    int index = func_ov016_02278cb0();
    float *pos = data_ov016_0227ec20[index].unk0;
    float *rot = data_ov016_0227ec24[index].unk0;
    int count = data_ov016_0227ec28[index].unk0;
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
    if (func_ov000_021b6618() == 1) {
        frame = *timer;
    }
    (*timer)--;
    if (*timer == 0xffff) {
        *timer = 0;
    }
    if (frame > count - 1) {
        frame = count - 1;
    }

    yIndex = frame;
    yIndex += count;
    zIndex = count * 2;
    x = FX32(rot[frame]);
    y = FX32(func_0205ee04(0.0f, rot[yIndex]));
    z = FX32(rot[zIndex]);
    func_ov000_021b65bc((s16)DEG_TO_IDX(x), (s16)DEG_TO_IDX(y), (s16)DEG_TO_IDX(z));

    data_ov000_02271780.position.x = FX32(pos[frame]);
    data_ov000_02271780.position.y = FX32(pos[yIndex]);
    zIndex = frame + count * 2;
    data_ov000_02271780.position.z = FX32(pos[zIndex]);
    return 0;
}
