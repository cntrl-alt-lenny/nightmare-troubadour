#include "../game/ov020_chain_state.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_piles.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_turn_view.h"

int Ov020_ResolveBeckoningLight(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int count;

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        gOv020_Chain.resolveValue = gOv020_HandCounts[effect->player & 1].value;
        return 0x7f;
    case 0x7f:
        if (gOv020_HandCounts[effect->player & 1].value == 0) {
            return 0x7e;
        }
        Ov020_DiscardHandCard(effect->player, 0, 0);
        return 0x7f;
    case 0x7e:
        count = gOv020_Chain.resolveValue;
        if (count >= 0x20) {
            count = 0x20;
        }
        Ov020_OpenCardList(effect->player, count + 6, effect->id, 0);
        gOv020_Chain.resolveValue = 0;
        return 0x7d;
    case 0x7d:
        if (gOv020_Chain.resolveValue < (u32)data_ov020_0227fc6c.dialogResult) {
            Ov020_ReturnGraveCardToHandOrExtra(effect, effect->player,
                                Ov020_GetListCardByOrder(gOv020_Chain.resolveValue + 1));
            gOv020_Chain.resolveValue++;
            return 0x7d;
        }
        return 0;
    }
    return 0;
}
