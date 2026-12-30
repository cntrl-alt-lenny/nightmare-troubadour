#include "../game/ov020_card_search.h"
#include "../game/ov020_slot_stats.h"
#include "../game/ov020_slot_effects.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_effect_steps.h"

extern int func_ov020_021d5490(Ov020Effect *effect, int player, int slot);
extern void Ov020_QueueDeckShuffle(int player);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern void func_ov020_0223ed30(int player, Ov020CardWord *card, int faceUp, int position, u32 sourceAndFlags);
extern void Ov020_DealEffectDamage(Ov020Effect *effect, int side, int amount);

int Ov020_ResolveParasiteParacide(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int handIndex;
    int freeSlot;
    Ov020CardWord *card;

    if (effect->category != 2) {
        if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.index * 2
                + Ov020_GetSlot(effect->player, effect->slot)->card.player) {
            return 0;
        }
        if (Ov020_GetSlot(effect->player, effect->slot)->faceUp == 0) {
            return 0;
        }
        Ov020_QueueAddPlayerEffect(1 - effect->player, effect->id, 5, effect->copy);
        func_ov020_021d5490(effect, effect->player, effect->slot);
        Ov020_QueueDeckShuffle(1 - effect->player);
    } else {
        switch (gOv020_Chain.resolveResult) {
        case 0x80:
            handIndex = Ov020_FindInHand(effect->player, effect->copy);
            if (handIndex >= 0) {
                if (Ov020_CountFreeMonsterZones(effect->player) == 0
                        || Ov020_CanSpecialSummon(effect->player) == 0) {
                    Ov020_DestroyHandCard(effect->player, handIndex, (const Ov020CardWord *)(&gOv020_Duel.players[effect->player & 1].hand[handIndex]), 0);
                    return 0;
                }
                gOv020_Chain.resolveValue = handIndex;
                return 0x7f;
            }
            return 0;
        case 0x7f:
            freeSlot = Ov020_FindFreeMonsterZone(effect->player);
            card = &gOv020_Duel.players[effect->player & 1].hand[gOv020_Chain.resolveValue];
            gOv020_Chain.resolveValue2 = freeSlot;
            func_ov020_0223ed30(effect->player, card, 1, 1, 1);
            return 0x7e;
        case 0x7e:
            Ov020_QueueAddSlotEffect(effect->player, gOv020_Chain.resolveValue2, effect->id, 5,
                    effect->player);
            Ov020_DealEffectDamage(effect, effect->player, 1000);
            return 0;
        }
    }
    return 0;
}
