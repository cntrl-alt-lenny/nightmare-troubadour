typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    u32 unk4;
    int unk8;
    int unkC;
    u32 unk10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021bea3c(int player, int slot);
extern int func_ov020_021bffb4(int player, int slot);

int Ov020_FitsSlotEmergencyProvisions(Ov020Effect *effect, int player, int slot) {
    if (effect->player != player) {
        return 0;
    }
    if (slot < 5) {
        if (func_ov020_021bea3c(player, slot) == 0) {
            return 0;
        }
    }
    if (func_ov020_021ca8b8(player, slot)->id == 0) {
        return 0;
    }
    if (effect->copy == func_ov020_021ca8b8(player, slot)->player + func_ov020_021ca8b8(player, slot)->index * 2) {
        return 0;
    }
    return func_ov020_021bffb4(player, slot) != 0;
}
