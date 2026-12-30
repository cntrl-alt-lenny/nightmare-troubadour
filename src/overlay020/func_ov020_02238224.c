#include "game/ov020_duel.h"
#include "game/ov020_player_fields.h"
#include "game/ov020_turn_view.h"

extern int func_ov020_021e04ec(u32 packed, int copy, int value);

int func_ov020_02238224(int player) {
    u32 index;
    Ov020CardWord *card;
    u32 packed;

    if (data_ov020_0228204c.scanIndex != 0) {
        return 1;
    }
    index = 0;
    if (gOv020_Duel_GraveCount[player & 1].value > index) {
        card = gOv020_Duel.players[player & 1].grave;
        packed = (((u32)player << 31) & 0x80000000) | 0x44e0000;
        do {
            if (card->id == 0x1459 && card->used == 0) {
                func_ov020_021e04ec(packed | (card->id & 0xffff),
                                    (u16)(card->player + card->index * 2), 0);
            }
            index++;
            card++;
        } while (index < gOv020_Duel.players[player & 1].graveCount);
    }
    data_ov020_0228204c.scanIndex++;
    return 0;
}
