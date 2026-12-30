#include "../game/ov020_events.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern int Ov020_SlotHasEffect(int player, int slot, int effectId);

int func_ov020_022357c4(int player) {
    u32 i;
    Ov020CardWord *card;
    u32 packed;
    Ov020Player *row;

    if (Ov020_SlotHasEffect(player, 0xb, 0x1181) == 0) {
        i = 0;
        if (gOv020_Duel_GraveCount[player & 1].value > i) {
            row = &gOv020_Duel.players[player & 1];
            card = row->grave;
            packed = (((unsigned int)player << 31) & 0x80000000) | 0x44e0000;
            do {
                if (card->id == 0x1181 && card->used == 0) {
                    if (func_ov020_021de258(packed | (card->id & 0xffff),
                            (u16)(card->player + card->index * 2), 0) != 0) {
                        return 0;
                    }
                }
                i++;
                card++;
            } while (i < row->graveCount);
        }
    }
    return 1;
}
