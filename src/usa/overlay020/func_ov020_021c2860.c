#include "../game/ov020_battle.h"

extern int Card_IsEffectMonster(int id);
extern int Ov020_CountActiveCards(int id);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Card_GetFlipKind(int id);
extern int Ov020_IsCardProhibited(int cardId, int copy);

int func_ov020_021c2860(Ov020BattleCard *card) {
    if (Card_IsEffectMonster(card->id) != 0) {
        if (card->unk24 != 0) {
            return 0;
        }
        if (Ov020_CountActiveCards(0x166c) != 0) {
            return 0;
        }
        if (card->mode != 0 && Ov020_SlotHasEffect(0, 11, 0x12bf) != 0) {
            return 0;
        }
        if (Card_GetFlipKind(card->id) == 1 && Ov020_CountActiveCards(0x148e) != 0) {
            return 0;
        }
        if (Ov020_IsCardProhibited(card->id, card->packed) != 0) {
            return 0;
        }
    }
    return 1;
}
