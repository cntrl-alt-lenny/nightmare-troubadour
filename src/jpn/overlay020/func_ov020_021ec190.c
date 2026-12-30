#include "../game/ov020_player.h"

struct NegationFlags {
    int trapsNegated[2];
    int spellsNegated[2];
    int monsterEffectsNegated[2];
    int flipEffectsNegated;
    int continuousTrapsNegated;
    int continuousSpellsNegated;
    int fieldSpellsNegated;
    int equipsNegated;
    int defenceMonstersNegated;
};

extern void func_ov020_021ec410(struct NegationFlags *state);
extern int Card_IsNegationException12D3Or147E(int card);
extern int Card_IsEffectMonster(int id);
extern int Ov020_IsSlotProhibited(int player, int slot);
extern int Card_GetFlipKind(int id);
extern int Ov020_IsTrapMonster(int player, int slot);
extern u32 Card_GetType(int id);
extern u32 Card_GetIcon(int id);
extern int func_ov020_021bdc08(int player, int slot, int cardId);
extern void func_ov020_021d1bf8(int player, int slot, int disabled);

int func_ov020_021ec190(void) {
    struct NegationFlags state;
    int changed = 0;
    int player;
    int slot;

    func_ov020_021ec410(&state);
    for (player = 0; player < 2; player++) {
        for (slot = 0; slot <= 10; slot++) {
            int id = Ov020_GetSlot(player, slot)->card.id;
            int negated = 0;
            if (id && Ov020_GetSlot(player, slot)->faceUp
                && !((Ov020_GetSlot(player, slot)->flags >> 1) & 1)
                && !Card_IsNegationException12D3Or147E(id)) {
                if (slot <= 4 && Card_IsEffectMonster(id)) {
                    if (state.monsterEffectsNegated[player]) negated = 1;
                    if (Ov020_IsSlotProhibited(player, slot)) negated = 1;
                    if (Ov020_GetSlot(player, slot)->card.used) negated = 1;
                    if (state.defenceMonstersNegated && Ov020_GetSlot(player, slot)->battlePosition) negated = 1;
                    if (state.flipEffectsNegated && Card_GetFlipKind(id) == 1) negated = 1;
                }
                if (slot >= 5 || Ov020_IsTrapMonster(player, slot)) {
                    if (Card_GetType(id) == 0x17) {
                        if (state.trapsNegated[player] == 2 && id != 0x1302) {
                            negated = 1;
                        } else if (state.trapsNegated[player] == 1) {
                            negated = 1;
                        }
                        if (state.continuousTrapsNegated && Card_GetIcon(id) == 4) negated = 1;
                    } else {
                        if (state.spellsNegated[player]) negated = 1;
                        if (state.continuousSpellsNegated && Card_GetIcon(id) == 4) negated = 1;
                    }
                    if (state.equipsNegated && func_ov020_021bdc08(player, slot, id)) negated = 1;
                    if (state.fieldSpellsNegated && slot == 10) negated = 1;
                }
                if ((Ov020_GetSlot(player, slot)->flags >> 6) & 1) negated = 1;
            }
            if (negated != ((Ov020_GetSlot(player, slot)->flags >> 5) & 1)) {
                func_ov020_021d1bf8(player, slot, negated);
                changed = 1;
            }
        }
    }
    return changed;
}
