#include "../game/ov020_card_tables.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_shared.h"
#include "../game/ov020_turn_view.h"

extern int func_ov020_0224f680(int player, const CardFunctionEntry *rule);
extern int func_ov020_0224e98c(int player);
extern int Ov020_CountSpellsAndTrapsWithFilters(int player, int countFaceUp, int countFaceDown, int includeFieldZone);
extern int Ov020_CountMonstersInGrave(int player);
extern int Ov020_GetSpecialSummonMask(int player, int copy);
extern void func_ov020_02229cb0(int player, int slot, int index, int action);

int func_ov020_0224f2bc(void) {
    int player = data_ov020_0227f9cc.turnPlayer;
    u32 i;
    const CardFunctionEntry *rule;
    int id;
    Ov020CardWord *entry;
    int useCard;

    switch (data_ov020_0227d1d8.substep) {
    case 0:
        for (i = 0, rule = gOv020_AiOpeningPlayRules; i < 46; i++, rule++) {
            if (func_ov020_0224f680(player, rule) != 0) {
                return 0;
            }
        }
        data_ov020_0227d1d8.substep++;
    case 1:
        if (func_ov020_0224e98c(player) != 0) {
            return 0;
        }
        data_ov020_0227d1d8.substep++;
    case 2:
        i = 0;
        if (i < gOv020_HandCounts[player & 1].value) {
            do {
                entry = &gOv020_Duel.players[player & 1].hand[i];
                id = entry->id;
                useCard = 0;
                switch (id) {
                case 0xfde:
                case 0xfdf:
                case 0xfe9:
                case 0x111c:
                case 0x1299:
                case 0x138a:
                case 0x13e9:
                case 0x1466:
                case 0x1483:
                case 0x1484:
                case 0x1485:
                case 0x1486:
                case 0x1487:
                case 0x14fc:
                case 0x16c5:
                case 0x16c6:
                case 0x16c7:
                case 0x16c8:
                case 0x16c9:
                case 0x16cb:
                case 0x16e4:
                    useCard = 1;
                    break;
                case 0x1578:
                    useCard = Ov020_CountSpellsAndTrapsWithFilters(player, 0, 1, 0) > 0;
                    break;
                case 0x1488:
                    useCard = Ov020_CountMonstersInGrave(1 - player) == 0;
                    break;
                }
                if (useCard && Ov020_GetSpecialSummonMask(player, entry->player + (entry->index << 1))) {
                    data_ov020_0227f9cc.selectionPlayer = player;
                    func_ov020_02229cb0(player, 0xb, i, 2);
                    data_ov020_0227f9cc.actionRunning = 1;
                    return 0;
                }
                i++;
            } while (i < gOv020_Duel.players[player & 1].handCount);
        }
        data_ov020_0227d1d8.substep++;
    }
    return 1;
}
