#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_turn_view.h"

extern int func_ov020_021c7ec0(int player);
extern int func_ov020_0223aa8c(int player, int copy);
extern int Ov020_CountMonsters(int player);
extern int func_ov020_021c13b0(int player, int cardId, int exceptPosition);
extern int Ov020_CountSpellsAndTraps(int a);
extern int Ov020_StartSelectedSummon(int normalOrSet, int special, int options);

int func_ov020_02253bb0(int player) {
    u32 i;
    int id, shouldSummon;
    Ov020CardWord *card;

    if (!func_ov020_021c7ec0(player)) {
        return 0;
    }
    i = 0;
    if (i < gOv020_HandCounts[player & 1].value) {
        card = gOv020_Duel.players[player & 1].hand;
        do {
            id = card->id;
            if (func_ov020_0223aa8c(player, card->player + (card->index << 1)) & 0x10) {
                shouldSummon = 0;
                switch (id) {
                case 0x1386:
                case 0x1387:
                case 0x1388:
                    shouldSummon = 1;
                    break;
                case 0x147b:
                    shouldSummon = gOv020_Duel.players[player & 1].handCount == 1;
                    break;
                case 0x154b:
                    shouldSummon = Ov020_CountMonsters(1 - player) &&
                            func_ov020_021c13b0(player, id, -1) >= 3;
                    break;
                case 0x13b5:
                    shouldSummon = Ov020_CountSpellsAndTraps(1 - player) &&
                            func_ov020_021c13b0(player, id, -1) >= 3;
                    break;
                }
                if (shouldSummon) {
                    data_ov020_0227fc6c.selectionPlayer = player;
                    data_ov020_0227fc6c.selectedPlayer = player;
                    {
                        Ov020CardWord *selected = gOv020_Duel.players[player & 1].hand;
                        int copy = selected[i].player + (selected[i].index << 1);
                        data_ov020_0227fc6c.selectedCopy = copy;
                    }
                    Ov020_StartSelectedSummon(1, 0, 1);
                    return 1;
                }
            }
            card++;
            i++;
        } while (i < gOv020_Duel.players[player & 1].handCount);
    }
    return 0;
}
