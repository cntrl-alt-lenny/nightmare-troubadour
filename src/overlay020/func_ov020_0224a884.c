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
extern int Card_IsMonster(int id);
extern int Card_IsToken(int id);
extern int func_ov020_021c06bc(int player, int slot, int a);

int func_ov020_0224a884(Ov020Effect *effect, Ov020Effect *previous) {
    int i;
    int side, slot, id;
    int pair;

    if (previous == 0) {
        return 0;
    }
    if (previous->player == effect->player) {
        return 0;
    }
    for (i = 0; i < previous->targetCount; i++) {
        pair = Ov020_GetTargetSlot(previous, i);
        side = (u8)pair;
        slot = (u8)((u16)pair >> 8);
        if (side == effect->player && slot <= 4) {
            id = func_ov020_021ca8b8(side, slot)->id;
            if (Card_IsMonster(id) != 0 && Card_IsToken(id) == 0) {
                if (effect->player == func_ov020_021c06bc(side, slot, 1)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
