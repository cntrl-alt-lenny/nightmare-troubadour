#include "../game/ov020_effect.h"
#include "../game/ov020_player_fields.h"

extern void Ov020_DiscardHandCard(int player, int handIndex, int opposing);
extern int Ov020_DestroySlots(Ov020Effect *effect, int mask);

int Ov020_ResolveDestroyAndSendHandToGrave(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int i;

    for (i = gOv020_HandCounts[(1 - effect->player) & 1].value - 1; i >= 0; i--) {
        Ov020_DiscardHandCard(1 - effect->player, i, 1);
    }
    Ov020_DestroySlots(effect, Ov020_GetFittingSlots(effect));
    return 0;
}
