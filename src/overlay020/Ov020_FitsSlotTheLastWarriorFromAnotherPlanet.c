typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c023c(Ov020Effect *card, int side, int slot, int check);

int Ov020_FitsSlotTheLastWarriorFromAnotherPlanet(Ov020Effect *effect, int player, int slot) {
    if (player != effect->player) {
        return 0;
    }
    if (slot > 4) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->id == 0) {
        return 0;
    }
    if (effect->copy == func_ov020_021ca8b8(player, slot)->unk0_13 + func_ov020_021ca8b8(player, slot)->unk0_22 * 2) {
        return 0;
    }
    return func_ov020_021c023c(effect, player, slot, 0) != 0;
}
