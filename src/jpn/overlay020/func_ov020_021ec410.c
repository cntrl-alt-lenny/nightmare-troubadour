#include "../game/ov020_duel.h"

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

extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Ov020_CountActiveCards(int id);
extern int Ov020_IsSlotProhibited(int player, int slot);
extern int func_ov020_021bac78(int player, int slot, int sourceId);
extern int Ov020_CountFaceUpCardsOf(int player, int id);

void func_ov020_021ec410(struct NegationFlags *state) {
    int player;
    int other;
    int slot;
    int id;

    state->flipEffectsNegated = 0;
    state->trapsNegated[0] = Ov020_SlotHasEffectValue(0, 11, 0x1679, 2) |
        Ov020_SlotHasEffect(1, 11, 0x1840);
    state->trapsNegated[1] = Ov020_SlotHasEffectValue(1, 11, 0x1679, 2) |
        Ov020_SlotHasEffect(0, 11, 0x1840);
    state->spellsNegated[0] = Ov020_SlotHasEffectValue(0, 11, 0x1679, 2);
    state->spellsNegated[1] = Ov020_SlotHasEffectValue(1, 11, 0x1679, 2);
    state->monsterEffectsNegated[0] = Ov020_SlotHasEffectValue(0, 11, 0x1679, 1);
    state->monsterEffectsNegated[1] = Ov020_SlotHasEffectValue(1, 11, 0x1679, 1);
    state->continuousTrapsNegated = Ov020_SlotHasEffect(0, 11, 0x1351);
    state->continuousSpellsNegated = Ov020_SlotHasEffect(0, 11, 0x1350);
    state->fieldSpellsNegated = Ov020_SlotHasEffect(0, 11, 0x134f);
    state->equipsNegated = Ov020_SlotHasEffect(0, 11, 0x134e);
    state->defenceMonstersNegated = Ov020_SlotHasEffect(0, 11, 0x12bf);
    if (Ov020_CountActiveCards(0x166c)) {
        state->monsterEffectsNegated[0] = state->monsterEffectsNegated[1] = 1;
    }
    for (player = 0; player < 2; player++) {
        if (state->monsterEffectsNegated[player]) continue;
        other = 1 - player;
        for (slot = 0; slot <= 4; slot++) {
            id = Ov020_GetSlot(player, slot)->card.id;
            if (id && Ov020_GetSlot(player, slot)->faceUp &&
                    !((Ov020_GetSlot(player, slot)->flags >> 1) & 1) &&
                    !(gOv020_Duel.leavingSlots & (1 << (slot + player * 16))) &&
                    !(state->defenceMonstersNegated && Ov020_GetSlot(player, slot)->battlePosition) &&
                    !Ov020_IsSlotProhibited(player, slot)) {
                switch (id) {
                case 0x1296:
                    if (func_ov020_021bac78(player, slot, 0x12d3)) {
                        state->trapsNegated[other] = 1;
                    } else {
                        state->trapsNegated[0] = state->trapsNegated[1] = 1;
                    }
                    break;
                case 0x15da:
                    state->spellsNegated[0] = state->spellsNegated[1] = 1;
                    break;
                }
            }
        }
    }
    if (state->continuousTrapsNegated) return;
    for (player = 0; player < 2; player++) {
        if (!state->trapsNegated[player] && Ov020_CountFaceUpCardsOf(player, 0x1302)) {
            if (!state->trapsNegated[0]) state->trapsNegated[0] = 2;
            if (!state->trapsNegated[1]) state->trapsNegated[1] = 2;
        }
    }
    for (player = 0; player < 2; player++) {
        if (!state->trapsNegated[player]) {
            if (Ov020_CountFaceUpCardsOf(player, 0x1360)) {
                state->spellsNegated[0] = state->spellsNegated[1] = 1;
            }
            if (Ov020_CountFaceUpCardsOf(player, 0x1495)) state->equipsNegated = 1;
            if (Ov020_CountFaceUpCardsOf(player, 0x148e)) state->flipEffectsNegated = 1;
        }
    }
}
