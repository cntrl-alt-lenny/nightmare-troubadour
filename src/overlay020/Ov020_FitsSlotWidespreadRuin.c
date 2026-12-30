typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 pad4;
    u16 unk6 : 3;
    u16 unk6_3 : 13;
    u16 unk8;
} Ov020Effect;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_GetSlotAttack(int player, int slot);

int Ov020_FitsSlotWidespreadRuin(Ov020Effect *effect, int player, int slot) {
    if (slot >= 5) {
        return 0;
    }
    if (effect->player == player) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->unk0 == 0) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->unk8 != 0) {
        return 0;
    }
    if (effect->unk6 != 0) {
        return effect->unk8 == Ov020_GetSlotAttack(player, slot);
    }
    return 1;
}
