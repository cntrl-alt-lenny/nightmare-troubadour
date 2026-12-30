#include "game/ov020_slot_stats.h"
#include "game/ov020_chain_state.h"
#include "game/ov020_duel.h"
#include "game/ov020_effect_steps.h"

extern int Ov020_CountActiveCards(int id);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern u32 Ov020_FindCard(u32 copy);
extern int Ov020_CanSpecialSummonFromGrave(int player, int fromPlayer, int idx);
extern void Ov020_StartSpecialSummonAskPosition(int player, Ov020CardWord *card, int arg2, u32 arg3);

int Ov020_ResolveMonsterReborn(Ov020Effect *effect) {
    if (effect->effectNegated) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CountActiveCards(0x12fb) > 0) {
            return 0;
        }
        if (Ov020_CountFreeMonsterZones(effect->player) == 0) {
            return 0;
        }
        if (Ov020_CanSpecialSummon(effect->player) == 0) {
            return 0;
        }
        if (effect->choiceCount == 1) {
            u32 location = Ov020_FindCard(effect->targets[0]);
            int player = (u8)location;
            int area = (u8)((u16)location >> 8);
            int index = (u16)(location >> 16);

            if (area == 14 && Ov020_CanSpecialSummonFromGrave(effect->player, player, index) != 0) {
                gOv020_Chain.targetIndex = Ov020_FindFreeMonsterZone(effect->player);
                Ov020_StartSpecialSummonAskPosition(effect->player, &gOv020_Duel.players[player & 1].grave[index], 1, 0x20);
                return 0x7f;
            }
        }
        return 0;
    case 0x7f:
        Ov020_QueueAddSlotEffect(effect->player, gOv020_Chain.targetIndex, effect->id, 5, 0);
        return 0;
    }
    return 0;
}
