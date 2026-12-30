#include "../game/ov020_field_selection.h"
#include "../game/ov020_prompt.h"
#include "../game/ov020_summon.h"
#include "../game/ov020_chain.h"
#include "game/ov020_ai_filter.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern int Ov020_TributeOwnSlot(int player, int slot);
extern int Ov020_DestroySlot(Ov020Effect *effect, int player, int slot);
extern int Ov020_FitsSlotDimensionMagic(Ov020Effect *effect, int player, int slot);
extern int func_ov020_021f9b9c(int player, int area, int filter);
extern int Ov020_FitsSlotDestroyAllMonsters(Ov020Effect *effect, int player, int slot);

int Ov020_ResolveDimensionMagic(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    u32 i;
    u32 count;

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CanSpecialSummon(effect->player) == 0) {
            return 0;
        }
        if (Ov020_CountFittingSlots(effect) == 0) {
            return 0;
        }
        count = gOv020_HandCounts[effect->player & 1].value;
        for (i = 0; i < count; i++) {
            if (Ov020_CountListableCards(effect->player, effect->id, i) != 0) {
                return 0x7f;
            }
            count = gOv020_Duel.players[effect->player & 1].handCount;
        }
        return 0;
    case 0x7f:
        Ov020_ShowPrompt(effect->player, 0x12);
        func_ov020_0222a3a8(Ov020_FitsSlotDimensionMagic);
        return 0x7e;
    case 0x7e:
        if (Ov020_IsTargetPicked() == 0) {
            return 0x7f;
        }
        Ov020_TributeOwnSlot(data_ov020_0227fc6c.selectedPlayer,
                data_ov020_0227fc6c.selectedArea + data_ov020_0227fc6c.selectedIndex);
        return 0x7d;
    case 0x7d:
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224bb94(effect->player, effect->id, func_ov020_021f9b9c);
        } else {
            Ov020_ShowPrompt(effect->player, 0x11e);
            func_ov020_0222a444(func_ov020_021f9b9c);
        }
        return 0x7c;
    case 0x7c:
        if (Ov020_IsTargetPicked() == 0) {
            return 0x7d;
        }
        gOv020_Chain.resolveValue = data_ov020_0227fc6c.selectedIndex;
        return 0x7b;
    case 0x7b:
        Ov020_StartSpecialSummonAskPosition(effect->player,
                &gOv020_Duel.players[effect->player & 1].hand[gOv020_Chain.resolveValue], 1,
                effect->id << 16);
        return 0x7a;
    case 0x7a:
        if (Ov020_CountSlotsWhere(effect, Ov020_FitsSlotDestroyAllMonsters) == 0) {
            return 0;
        }
        Ov020_AskYesNo(0x68);
        return 0x79;
    case 0x79:
        if (data_ov020_0227fc6c.dialogResult == 0) {
            return 0;
        }
        func_ov020_0222a3a8(Ov020_FitsSlotDestroyAllMonsters);
        return 0x78;
    case 0x78:
        if (Ov020_IsTargetPicked() == 0) {
            return 0x7a;
        }
        Ov020_DestroySlot(effect, data_ov020_0227fc6c.selectedPlayer, data_ov020_0227fc6c.selectedArea + data_ov020_0227fc6c.selectedIndex);
        return 0;
    }
    return 0;
}
