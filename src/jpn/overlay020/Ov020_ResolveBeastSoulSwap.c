#include "../game/ov020_field_selection.h"
#include "../game/ov020_prompt.h"
#include "../game/ov020_summon.h"
#include "../game/ov020_card_search.h"
#include "game/ov020_ai_filter.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_ReturnSlotToHand(Ov020Effect *effect, int player, int slot);
extern u32 Card_GetLevel(int id);
extern int Ov020_CanActivateSummonFromHandList(Ov020Effect *effect, Ov020Effect *context);
extern int func_ov020_021f99a4(int player, int area, int filter);

int Ov020_ResolveBeastSoulSwap(Ov020Effect *effect, Ov020Effect *context) {
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_IsTargetStillThere(effect, 0, 0) != 0) {
            int target = Ov020_GetTargetSlot(effect, 0);
            int player = target & 0xff;
            int slot = ((u16)target >> 8) & 0xff;

            if (Ov020_EffectStillFitsSlot(effect, player, slot) != 0) {
                Ov020Slot *place = Ov020_GetSlot(player, slot);

                gOv020_Chain.targetIndex =
                    Ov020_GetSlot(player, slot)->card.index * 2 + place->card.player;
                Ov020_ReturnSlotToHand(effect, player, slot);
                return 0x7f;
            }
        }
        return 0;
    case 0x7f:
        if (Ov020_FindInHand(effect->player, gOv020_Chain.targetIndex) < 0) {
            return 0;
        }
        effect->targets[2] = Card_GetLevel(Ov020_GetCopyCardId(gOv020_Chain.targetIndex));
        if (Ov020_CanActivateSummonFromHandList(effect, context) != 0) {
            return 0x7d;
        }
        return 0;
    case 0x7d:
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224b90c(effect->player, effect->id, func_ov020_021f99a4);
        } else {
            Ov020_ShowPrompt(effect->player, 0x11e);
            func_ov020_0222a1bc(func_ov020_021f99a4);
        }
        return 0x7c;
    case 0x7c:
        if (Ov020_IsTargetPicked() == 0) {
            return 0x7d;
        }
        Ov020_StartSpecialSummonAskPosition(effect->player,
            &gOv020_Duel.players[effect->player & 1].hand[data_ov020_0227f9cc.selectedIndex], 1,
            effect->id << 16);
        return 0;
    }
    return 0;
}
