#include "game/ov020_shared.h"

extern Ov020DuelView data_ov020_0228204c;
extern Ov020_02282a4c data_ov020_02282a4c;

extern void Ov020_StartPlayerRequest(int player, int kind, u16 first, u16 second);

void Ov020_RequestRandomDiscard(int player, int opposingEffect, int count) {
    if (data_ov020_0228204c.unka4c != 0 && data_ov020_0228204c.unka50 == player
        && data_ov020_0228204c.unka54 == 3) {
        data_ov020_02282a4c.unk5e += count;
        return;
    }
    Ov020_StartPlayerRequest(player, 3, (u16)opposingEffect, (u16)count);
}
