#include "game/ov020_ai_filter.h"
#include "../game/ov020_field_selection.h"
#include "../game/ov020_prompt.h"
#include "../game/ov020_summon.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_CanActivateSpecialSummonWithFreeZone(Ov020Effect *effect, Ov020Effect *unusedContext);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern int func_ov020_021f9b9c(int player, int slot, int index);

int func_ov020_022075d8(Ov020Effect *effect, Ov020Effect *previous) {
    int player = effect->player ^ effect->swapPlayer;
    int i;
    int flag;

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CanActivateSpecialSummonWithFreeZone(effect, previous) == 0) {
            return 0;
        }
        i = 0;
        if (i < gOv020_HandCounts[player & 1].value) {
            do {
                if (Ov020_CountListableCards(player, effect->id, i) != 0) {
                    return 0x7f;
                }
                i++;
            } while (i < gOv020_Duel.players[player & 1].handCount);
        }
        return 0;
    case 0x7f:
        if (gOv020_PlayerTypes[player] == 1) {
            func_ov020_0224bb94(effect->player, effect->id, func_ov020_021f9b9c);
        } else {
            Ov020_ShowPrompt(player, 0x11e);
            func_ov020_0222a444(func_ov020_021f9b9c);
        }
        return 0x7e;
    case 0x7e:
        if (Ov020_IsTargetPicked() == 0) {
            return 0x7f;
        }
        gOv020_Chain.resolveValue = data_ov020_0227fc6c.selectedIndex;
        return 0x7d;
    case 0x7d:
        flag = 0;
        if (effect->id == 0x165b) {
            flag = 1;
        }
        Ov020_StartSpecialSummonAskPosition(player, &gOv020_Duel.players[player & 1].hand[gOv020_Chain.resolveValue], 1,
                            (u16)flag | (effect->id << 16));
        return 0;
    }
    return 0;
}
