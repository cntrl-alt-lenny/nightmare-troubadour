#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_GetSlotSpellCounterCount(int player, int slot);
extern void Ov020_QueueChangeCappedCounters(int player, int slot, int change);

int Ov020_ResolveExhaustingSpell(Ov020Effect *unusedEffect, Ov020Effect *unusedPrevious) {
    int player;
    int slot;
    int i;

    for (i = 0; i < 2; i++) {
        player = data_ov020_0227fc6c.turnPlayer ^ i;
        for (slot = 0; slot <= 10; slot++) {
            if (Ov020_GetSlot(player, slot)->faceUp != 0) {
                int counters = Ov020_GetSlotSpellCounterCount(player, slot);

                if (counters != 0) {
                    Ov020_QueueChangeCappedCounters(player, slot, -counters);
                }
            }
        }
    }
    return 0;
}
