#include "../game/ov020_chain_state.h"
#include "../game/ov020_player.h"
#include "../game/ov020_request_values.h"

extern void Ov020_RequestDieRoll(int player, int effectId);
extern int Ov020_TryAddSlotEffect(Ov020Effect *effect, int player, int slot, u16 keyOrSource,
        u16 kindAndParameter, u16 value);

int Ov020_ResolveRollForMonsterStatChange(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int slot;
    int player;

    if (effect->effectNegated) {
        return 0;
    }
    switch (effect->id) {
    case 0x12cf:
        player = effect->player;
        break;
    case 0x12d0:
        player = 1 - effect->player;
        break;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        Ov020_RequestDieRoll(effect->player, effect->slot);
        return 0x7f;
    case 0x7f:
        for (slot = 0; slot < 5; slot++) {
            if (Ov020_GetSlot(player, slot)->faceUp != 0
                    && Ov020_GetSlot(player, slot)->card.id != 0) {
                Ov020_TryAddSlotEffect(effect, player, slot, effect->id, 2,
                        data_ov020_0228066c.replyValues[0]);
            }
        }
        return 0;
    }
    return 0;
}
