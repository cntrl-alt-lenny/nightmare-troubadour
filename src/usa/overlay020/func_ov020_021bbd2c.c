#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

int func_ov020_021bbd2c(int player, int copy) {
    u32 i = 0;

    if (i < gOv020_ExtraCounts[player & 1].value) {
        Ov020CardWord *card;
        Ov020Player *p;

        p = &gOv020_Duel.players[player & 1];
        card = p->extra;
        do {
            if (copy == card->player + card->index * 2) {
                return i;
            }
            i++;
            card++;
        } while (i < p->extraCount);
    }
    return -1;
}
