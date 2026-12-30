typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    int player;
    int other;
    int direct;
    int padC[4];
    int slot;
    int otherSlot;
} Ov020Battle;

extern Ov020Battle gOv020_Battle;
extern int Ov020_GetSlotAttack(int player, int slot);
extern void func_ov020_021c73f0(int player, int slot, int *stats);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);

int func_ov020_0224fa80(int player, int slot) {
    int stats[6];
    int attack = Ov020_GetSlotAttack(gOv020_Battle.player, gOv020_Battle.slot);

    func_ov020_021c73f0(player, slot, stats);
    if (func_ov020_021ca8b8(player, slot)->unk8 != 0) {
        int margin = stats[5] + 1 - attack;
        int otherCard;

        if (margin > 0) {
            margin = 0;
        }
        otherCard = func_ov020_021ca8b8(player, slot)->unk0 != 0x139c;
        return otherCard + (margin + 1);
    }
    return (stats[4] - attack) * 2;
}
