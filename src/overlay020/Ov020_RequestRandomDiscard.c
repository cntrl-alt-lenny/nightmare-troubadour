#include "game/ov020_request_values.h"
#include "game/ov020_turn_view.h"

extern void Ov020_StartPlayerRequest(int player, int kind, u16 first, u16 second);

void Ov020_RequestRandomDiscard(int player, int opposingEffect, int count) {
    if (data_ov020_0228204c.requestActive != 0 && data_ov020_0228204c.requestPlayer == player
        && data_ov020_0228204c.requestKind == 3) {
        data_ov020_02282a4c.requestValues[1] += count;
        return;
    }
    Ov020_StartPlayerRequest(player, 3, (u16)opposingEffect, (u16)count);
}
