typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 13;
    u16 targetCount : 3;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 unk4;
    int unk8;
    int unkC;
    u32 unk10;
    u32 unk14;
} Unk_021ca8b8;

extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_EffectFitsSlot(Ov020Effect *effect, int player, int slot);

int func_ov020_0224ad20(Ov020Effect *effect, Ov020Effect *previous) {
    int pair, side, slot;
    int savedC, saved8;
    int result;

    if (previous == 0) {
        return 0;
    }
    if (previous->player == effect->player) {
        return 0;
    }
    if (previous->targetCount == 1) {
        pair = Ov020_GetTargetSlot(previous, 0);
        side = (u8)pair;
        slot = (u8)((u16)pair >> 8);
        if (Ov020_EffectFitsSlot(effect, side, slot) != 0) {
            savedC = func_ov020_021ca8b8(side, slot)->unkC;
            saved8 = func_ov020_021ca8b8(side, slot)->unk8;
            func_ov020_021ca8b8(side, slot)->unkC = 0;
            func_ov020_021ca8b8(side, slot)->unk8 = 1;
            result = Ov020_EffectFitsSlot(previous, side, slot);
            func_ov020_021ca8b8(side, slot)->unkC = savedC;
            func_ov020_021ca8b8(side, slot)->unk8 = saved8;
            if (result == 0) {
                return 1;
            }
        }
    }
    return 0;
}
