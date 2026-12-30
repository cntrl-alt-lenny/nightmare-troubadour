#include "../game/ov020_chain_state.h"
#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

typedef int (*Ov020SlotTest)(Ov020Effect *effect, int player, int slot);
extern int Ov020_CountSlotsWhere(Ov020Effect *effect, Ov020SlotTest test);
extern void Ov020_DealEffectDamage(Ov020Effect *effect, int side, int amount);
extern void Ov020_QueueGainLifePoints(int side, int amount);
extern int Ov020_IsFaceUpEffectMonster(Ov020Effect *effect, int player, int slot);

int Ov020_ResolveFlipAndCountEffectMonsters(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int player, slot, i, count;

    if (effect->effectNegated) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        for (i = 0; i < 2; i++) {
            player = data_ov020_0227f9cc.turnPlayer ^ i;
            for (slot = 0; slot < 5; slot++) {
                if (Ov020_GetSlot(player, slot)->card.id != 0 &&
                        Ov020_GetSlot(player, slot)->faceUp == 0 &&
                        Ov020_GetSlot(player, slot)->battlePosition != 0) {
                    Ov020_FlipCardByEffect(effect, player, slot, 2);
                }
            }
        }
        return 0x7f;
    case 0x7f:
        count = Ov020_CountSlotsWhere(effect, Ov020_IsFaceUpEffectMonster);
        switch (effect->id) {
        case 0x135c:
            Ov020_DealEffectDamage(effect, 1 - effect->player, count * 500);
            break;
        case 0x1635:
            Ov020_QueueGainLifePoints(effect->player, count * 400);
            break;
        }
        return 0;
    }
    return 0;
}
