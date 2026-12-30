#include "../game/ov020_chain_state.h"
#include "../game/ov020_player_fields.h"

extern int Ov020_RemoveSlotsFromPlay(Ov020Effect *effect, int mask, int flags);
extern void Ov020_QueueRemoveHandCardAndCheckPenalty(int player, int handIndex);

int Ov020_StartCardOfSanctity(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    switch (gOv020_Chain.startState) {
    case 0:
        Ov020_RemoveSlotsFromPlay(effect, ~(1 << (effect->slot + (effect->player << 4))) & (0xffff << (effect->player << 4)), 0);
        gOv020_Chain.startState++;
        return 0;
    case 1:
        if (gOv020_HandCounts[effect->player & 1].value == 0) {
            gOv020_Chain.startState++;
            return 0;
        }
        Ov020_QueueRemoveHandCardAndCheckPenalty(effect->player, 0);
        return 0;
    }
    return 1;
}
