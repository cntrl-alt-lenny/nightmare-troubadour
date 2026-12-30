typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

extern int func_ov020_021c9d34(int player);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Ov020_CountMonsters(int player);
extern int Ov020_CountListableCards(int player, int card, int filter);

int Ov020_CanActivateRemoveFromOpposingGrave(Ov020Effect *effect) {
    int count;

    if (func_ov020_021c9d34(effect->player) == 0) {
        return 0;
    }
    if (Ov020_SlotHasEffect(effect->player, 11, 0x14a0) != 0) {
        count = Ov020_CountMonsters(effect->player);
    } else {
        count = Ov020_CountListableCards(effect->player, effect->id, 0);
    }
    return count > 0;
}
