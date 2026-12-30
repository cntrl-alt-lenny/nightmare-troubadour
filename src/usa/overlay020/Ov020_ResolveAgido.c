#include "../game/ov020_prompt.h"
#include "../game/ov020_summon.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_request_values.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CountFreeMonsterZones(int player);
extern void Ov020_RequestDieRoll(int player, int effectId);

int Ov020_ResolveAgido(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CanSpecialSummon(effect->player) == 0) {
            return 0;
        }
        if (Ov020_CountFreeMonsterZones(effect->player) == 0) {
            return 0;
        }
        Ov020_RequestDieRoll(effect->player, effect->slot);
        return 0x7f;
    case 0x7f:
        if (Ov020_CountListableCards(effect->player, effect->id, data_ov020_0228066c.replyValues[0]) == 0) {
            return 0;
        }
        if (gOv020_PlayerTypes[effect->player] == 1) {
            data_ov020_0227fc6c.dialogResult = 1;
        } else {
            Ov020_AskYesNo(0x2f);
        }
        return 0x7e;
    case 0x7e:
        if (data_ov020_0227fc6c.dialogResult == 0) {
            return 0;
        }
        Ov020_OpenCardList(effect->player, 6, effect->id, data_ov020_0228066c.replyValues[0]);
        return 0x7d;
    case 0x7d:
        Ov020_StartSpecialSummonAskPosition(effect->player, Ov020_GetChosenListCard(), 1, 0x20);
        return 0;
    }
    return 0;
}
