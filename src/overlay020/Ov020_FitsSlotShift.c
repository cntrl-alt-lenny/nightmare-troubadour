typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    int player;
    int other;
    u8 pad8[0x1c - 0x8];
    int slot;
    int otherSlot;
} Ov020Battle;

extern Ov020Battle gOv020_Battle;

extern int func_ov020_021c0274(int player, int slot);
extern int Ov020_CanAttackMonster(int player, int slot, int other, int otherSlot, int arg4);

int Ov020_FitsSlotShift(Ov020Effect *effect, int player, int slot) {
    if (slot >= 5) {
        return 0;
    }
    if (effect->player != player) {
        return 0;
    }
    if (func_ov020_021c0274(player, slot) == 0) {
        return 0;
    }
    if (gOv020_Battle.other == player && gOv020_Battle.otherSlot == slot) {
        return 0;
    }
    return Ov020_CanAttackMonster(gOv020_Battle.player, gOv020_Battle.slot, player, slot, 0);
}
