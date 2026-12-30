#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern int Card_HasSameName(int first, int second);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForEitherNamedGraveSummon(int player, int effectId, int unusedFilter) {
    int ids[2];
    u32 i;
    int j;
    Ov020CardWord *card;
    Ov020Player *owner;

    switch (effectId) {
    case 0x1294:
        ids[0] = 0x1291;
        ids[1] = 0x1293;
        break;
    case 0x1631:
        ids[0] = 0xfc9;
        ids[1] = 0x1377;
        break;
    }
    i = 0;
    if (gOv020_Duel_GraveCount[player & 1].value > i) {
        owner = &gOv020_Duel.players[player & 1];
        card = owner->grave;
        do {
            for (j = 0; j < 2; j++) {
                if (Card_HasSameName(card->id, ids[j]) != 0) {
                    Ov020_AddToCardList(player, 0xe, i);
                    break;
                }
            }
            i++;
            card++;
        } while (i < owner->graveCount);
    }
}
