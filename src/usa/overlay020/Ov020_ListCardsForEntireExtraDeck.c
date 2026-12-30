#include "../game/ov020_player_fields.h"
#include "game/ov020_areas.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_list_actions.h"

void Ov020_ListCardsForEntireExtraDeck(int playerArg, int unused1, int unused2)
{
    u32 player = playerArg;
    u32 side = player & 1;
    u32 i = 0;
    if (gOv020_ExtraCounts[side].value > i) {
        do {
            Ov020_AddToCardList(player, EXTRA_DECK, i);
            i++;
        } while (i < gOv020_Duel.players[side].extraCount);
    }
}
