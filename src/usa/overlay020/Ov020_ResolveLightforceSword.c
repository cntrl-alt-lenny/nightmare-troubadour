#include "../game/ov020_turn_view.h"
#include "../game/ov020_request_values.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_chain_state.h"
#include "game/ov020_areas.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_queue_moves.h"
#include "../game/ov020_request.h"
#include "../game/ov020_slot_effects.h"

int Ov020_ResolveLightforceSword(Ov020Effect *p, Ov020Effect *unusedPrevious) {
    Ov020CardWord *node;
    unsigned char kind;
    if (p->effectNegated) return 0;
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (gOv020_HandCounts[(1 - p->player) & 1].value == 0) return 0;
        Ov020_RequestRandomHandIndexOrRemoval(1 - p->player, 0);
        return 0x7f;
    case 0x7f:
        node = Ov020_GetCardWord(1 - p->player, HAND, data_ov020_0228066c.replyValues[0]);
        kind = (data_ov020_0227fc6c.turnPlayer == p->player) + 6;
        Ov020_QueueAddPlayerEffect((1 - p->player), p->id, (u16)((kind << 4) | 1), (u16)(node->index * 2 + node->player));
        Ov020_QueueRemoveFromPlayByHandCopy(1 - p->player, node, 0x81);
        return 0;
    }
    return 0;
}
