#include "game/ov020_ai_filter.h"
#include "../game/ov020_field_selection.h"
#include "../game/ov020_prompt.h"
#include "../game/ov020_battle.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_request_values.h"
#include "../game/ov020_turn_view.h"

extern int func_ov020_02255320(int kind, int a, int b, int c);
extern int func_ov020_0223a02c(int player, int area, int index);
extern int func_ov020_02239dfc(int player, int area, int index);
extern int Ov020_FilterControlExchangeMonster(int player, int area, int index);
extern int Ov020_FilterRequestPlayerMonster(int player, int area, int index);
extern int func_ov020_02239e68(int player, int area, int index);

int func_ov020_02239b3c(int player, int id, int unused) {
    switch (data_ov020_0227fc6c.requestState) {
    case 0:
        switch (id) {
        case 0x12dc:
            Ov020_ShowPrompt(player, 0x12);
            if (gOv020_PlayerTypes[player] == 1) {
                func_ov020_0224bb94(player, id, func_ov020_0223a02c);
            } else {
                func_ov020_0222a444(func_ov020_0223a02c);
            }
            break;
        case 0x139c:
            gOv020_Battle.player = 1 - player;
            gOv020_Battle.slot = data_ov020_0228066c.requestValues[1];
            func_ov020_02255320(0xb, data_ov020_0228066c.requestValues[1], player, -1);
            func_ov020_02255320(0xa, 0, 0, 0);
            Ov020_ShowPrompt(player, 0xde);
            if (gOv020_PlayerTypes[player] == 1) {
                func_ov020_0224bb94(player, id, func_ov020_02239dfc);
            } else {
                func_ov020_0222a444(func_ov020_02239dfc);
            }
            break;
        case 0x142a:
            Ov020_ShowPrompt(player, 0x95);
            if (gOv020_PlayerTypes[player] == 1) {
                func_ov020_0224bb94(player, id, Ov020_FilterControlExchangeMonster);
            } else {
                func_ov020_0222a444(Ov020_FilterControlExchangeMonster);
            }
            break;
        case 0x1544:
        case 0x15f3:
            Ov020_ShowPrompt(player, 0x7b);
            if (gOv020_PlayerTypes[player] == 1) {
                func_ov020_0224bb94(player, id, Ov020_FilterRequestPlayerMonster);
            } else {
                func_ov020_0222a444(Ov020_FilterRequestPlayerMonster);
            }
            break;
        case 0x16df:
            if (gOv020_PlayerTypes[player] == 1) {
                func_ov020_0224bb94(player, id, func_ov020_02239e68);
            } else {
                func_ov020_0222a444(func_ov020_02239e68);
            }
            break;
        }
        data_ov020_0227fc6c.requestState++;
        return 0;
    case 1:
        if (Ov020_IsTargetPicked() != 0) {
            data_ov020_0228066c.replyValues[0] = (u8)data_ov020_0227fc6c.selectedPlayer
                | ((u8)(data_ov020_0227fc6c.selectedArea + data_ov020_0227fc6c.selectedIndex) << 8);
            data_ov020_0227fc6c.requestState++;
            return 0;
        }
        data_ov020_0227fc6c.requestState--;
        return 0;
    default:
        return 1;
    }
}
