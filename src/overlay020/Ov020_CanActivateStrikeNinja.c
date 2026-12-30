typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 : 4;
    u16 unk4_0 : 5;
    u16 copy : 8;
} Ov020Effect;

extern int func_ov020_021c9d34(int player);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern int Ov020_CountListableCards(int player, int card, int filter);

int Ov020_CanActivateStrikeNinja(Ov020Effect *effect) {
    if (func_ov020_021c9d34(effect->player) == 0) {
        return 0;
    }
    if (Ov020_SlotHasEffectValue(effect->player, 11, 0x16b8, effect->copy) != 0) {
        return 0;
    }
    return Ov020_CountListableCards(effect->player, effect->id, 0) >= 2;
}
