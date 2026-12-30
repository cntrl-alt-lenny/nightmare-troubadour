typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

extern UnkCount data_ov020_02281058[];

extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Ov020_CountMonsters(int player);
extern int Ov020_CountSpellsAndTraps(int a);
extern int Ov020_CountInHand(int player, int cardId);
extern int func_ov020_021c45c8(int player, int cardId);

int func_ov020_022336c0(int player) {
    int other;

    if (Ov020_SlotHasEffect(player, 11, 0x14ff) == 0) {
        return 0;
    }
    if (data_ov020_02281058[player & 1].unk0 != 0) {
        return 0;
    }
    if (Ov020_CountMonsters(player) != 0) {
        return 0;
    }
    if (Ov020_CountSpellsAndTraps(player) != 0) {
        return 0;
    }
    other = 1 - player;
    if (Ov020_CountInHand(other, 0x14ff) == 0 && func_ov020_021c45c8(other, 0x14ff) == 0) {
        return 0;
    }
    return 1;
}
