#include "game/ov020_card_word.h"
#include "game/ov020_list_actions.h"
#include "game/ov020_slot_stats.h"
#include "game/ov020_prompt.h"
#include "game/ov020_chain_state.h"
#include "game/ov020_effect_steps.h"

extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CountFreeMonsterZones(int player);
extern void Ov020_StartSpecialSummonAskPosition(int player, Ov020CardWord *card, int arg2, u32 arg3);

int Ov020_ResolveSummonFusionWithEffectId(Ov020Effect *effect) {
    if (effect->effectNegated) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CanSpecialSummon(effect->player) == 0) {
            return 0;
        }
        if (Ov020_CountFreeMonsterZones(effect->player) == 0) {
            return 0;
        }
        if (Ov020_CountListableCards(effect->player, effect->id, 0) == 0) {
            return 0;
        }
        Ov020_ShowPrompt(effect->player, 0x1a);
        return 0x7f;
    case 0x7f:
        Ov020_OpenCardList(effect->player, 6, effect->id, 0);
        return 0x7e;
    case 0x7e:
        gOv020_Chain.resolveValue = Ov020_FindFreeMonsterZone(effect->player);
        Ov020_StartSpecialSummonAskPosition(effect->player, Ov020_GetChosenListCard(), 1, 0);
        return 0x7d;
    case 0x7d:
        Ov020_QueueAddSlotEffect(effect->player, gOv020_Chain.resolveValue, effect->id, 2, 0);
        return 0;
    }
    return 0;
}
