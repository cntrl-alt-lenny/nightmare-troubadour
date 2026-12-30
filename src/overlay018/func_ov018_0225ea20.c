typedef unsigned int u32;
typedef int s32;

typedef struct {
    char pad0[0x2bc];
    s32 unk2bc;
    s32 unk2c0;
    u32 unk2c4_0 : 9;
    u32 unk2c4_9 : 2;
    s32 unk2c4_11 : 10;
    u32 unk2c4_21 : 4;
    u32 unk2c4_25 : 7;
} Struct_ov018_022602c0;

extern Struct_ov018_022602c0 data_ov018_022602c0;

#define ABS(x) ((x) >= 0 ? (x) : -(x))

void func_ov018_0225ea20(int index, int fast)
{
    Struct_ov018_022602c0 *state = &data_ov018_022602c0;
    int target = (index << 7) + 0x40;
    int delta;

    state->unk2c4_0 = state->unk2c0;
    state->unk2c4_11 = target - state->unk2c0;
    if (ABS(delta = state->unk2c4_11) < 2) {
        state->unk2c0 = target;
        return;
    }
    if (delta < 0) {
        delta = -delta;
    }
    if (delta > 0x100) {
        state->unk2c4_11 -= 0x200;
    }
    if (fast) {
        state->unk2c4_11 += state->unk2c4_11 / 8;
    }
    state->unk2bc = 0x100000;
}
