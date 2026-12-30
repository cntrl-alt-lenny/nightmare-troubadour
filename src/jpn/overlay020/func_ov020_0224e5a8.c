#include "../game/ov020_card_tables.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_shared.h"
#include "../game/ov020_turn_view.h"

extern int func_ov020_0224f680(int player, const CardFunctionEntry *rule);
extern int Ov020_FindFreeSpellZone(int player);
extern int func_ov020_02242380(int player);
extern int Ov020_PassesCardBanAndLifePointChecks(int player, int cardId);
extern int func_ov020_02242914(int player, int id);
extern int func_ov020_021c7efc(int player);
extern int Ov020_IsSpellTrapSetBlocked(int cardId);
extern u32 Card_GetType(int id);
extern u32 Card_GetIcon(int id);
extern int Ov020_CountActiveCards(int id);
extern void func_ov020_02229cb0(int player, int slot, int index, int action);
extern int func_ov020_02244330(int player, int copy, int mode);
extern int Ov020_GetSpecialSummonMask(int player, int copy);
extern void func_ov020_0221ea74(int event, u32 details);

int func_ov020_0224e5a8(void) {
    int player = data_ov020_0227f9cc.turnPlayer;
    int accept;
    int id;
    int result;
    u32 i;

    switch (data_ov020_0227d1d8.substep) {
    case 0:
        for (i = 0; i < 43; i++) {
            if (func_ov020_0224f680(player, &gOv020_AiClosingPlayCards[i]) != 0) {
                return 0;
            }
        }
        data_ov020_0227d1d8.substep++;
        /* fall through */
    case 1:
        if (Ov020_FindFreeSpellZone(player) >= 0 && func_ov020_02242380(player) != 0) {
            if (data_ov020_0227d1d8.unk8 < gOv020_HandCounts[player & 1].value) {
                do {
                    id = gOv020_Duel.players[player & 1].hand[data_ov020_0227d1d8.unk8].id;
                    if (Ov020_PassesCardBanAndLifePointChecks(player, id) != 0 && func_ov020_02242914(player, (u16)id) != 0 &&
                        func_ov020_021c7efc(player) != 0 && Ov020_IsSpellTrapSetBlocked(id) == 0) {
                        accept = 0;
                        switch (Card_GetType(id)) {
                        case 0x16:
                            if (Card_GetIcon(id) == 5 || Ov020_CountActiveCards(0x49c) != 0) {
                                accept = 1;
                            }
                            break;
                        case 0x17:
                            accept = 1;
                            break;
                        }
                        if (player != gOv020_Duel.players[player & 1].hand[data_ov020_0227d1d8.unk8].player) {
                            accept = 0;
                        }
                        switch (id) {
                        case 0x10dd:
                            accept = 1;
                            break;
                        case 0x131e:
                            accept = 1;
                            break;
                        case 0x138f:
                            accept = 0;
                            break;
                        }
                        if (accept != 0) {
                            data_ov020_0227f9cc.selectionPlayer = player;
                            func_ov020_02229cb0(player, 11, data_ov020_0227d1d8.unk8, 7);
                            data_ov020_0227f9cc.actionRunning = 1;
                            return 0;
                        }
                    }
                    data_ov020_0227d1d8.unk8++;
                } while (data_ov020_0227d1d8.unk8 < gOv020_Duel.players[player & 1].handCount);
            }
        }
        data_ov020_0227d1d8.substep++;
        return 0;
    case 2:
        i = 0;
        if (i < gOv020_HandCounts[player & 1].value) {
            do {
                id = gOv020_Duel.players[player & 1].hand[i].id;
                result = 0;
                switch (id) {
                case 0x127d:
                case 0x127e:
                case 0x127f:
                case 0x12a5:
                case 0x154a:
                    result = func_ov020_02244330(player,
                        gOv020_Duel.players[player & 1].hand[i].player +
                            gOv020_Duel.players[player & 1].hand[i].index * 2, 1);
                    break;
                }
                if (result != 0 && Ov020_GetSpecialSummonMask(player,
                        gOv020_Duel.players[player & 1].hand[i].player +
                            gOv020_Duel.players[player & 1].hand[i].index * 2) != 0) {
                    data_ov020_0227f9cc.selectionPlayer = player;
                    func_ov020_02229cb0(player, 11, i, 2);
                    data_ov020_0227f9cc.actionRunning = 1;
                    return 0;
                }
                i++;
            } while (i < gOv020_Duel.players[player & 1].handCount);
        }
        data_ov020_0227d1d8.substep++;
        /* fall through */
    case 3:
        func_ov020_0221ea74(4, 0);
        return 1;
    }
    return 1;
}
