#include "game/ov020_battle.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u8 pad0[0x5e];
    u16 unk5e;
    u8 pad60[0xc];
    u16 unk6c;
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;

extern void Ov020_ShowPrompt(int player, int text);
extern void func_ov020_0224dcf4(int player, int id, int (*filter)(int player, int slot, int index));
extern void func_ov020_0222c5a4(int (*filter)(int player, int slot, int index));
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int func_ov020_0223c18c(int player, int area, int index);
extern int func_ov020_0223bf5c(int player, int area, int index);
extern int Ov020_FilterControlExchangeMonster(int player, int area, int index);
extern int Ov020_FilterRequestPlayerMonster(int player, int area, int index);
extern int func_ov020_0223bfc8(int player, int area, int index);

int func_ov020_0223bc9c(int player, int id) {
    switch (data_ov020_0228204c.requestState) {
    case 0:
        switch (id) {
        case 0x12dc:
            Ov020_ShowPrompt(player, 0x12);
            if (gOv020_PlayerTypes[player] == 1) {
                func_ov020_0224dcf4(player, id, func_ov020_0223c18c);
            } else {
                func_ov020_0222c5a4(func_ov020_0223c18c);
            }
            break;
        case 0x139c:
            gOv020_Battle.player = 1 - player;
            gOv020_Battle.slot = data_ov020_02282a4c.unk5e;
            Ov020_StartScreenCommand(0xb, data_ov020_02282a4c.unk5e, player, -1);
            Ov020_StartScreenCommand(0xa, 0, 0, 0);
            Ov020_ShowPrompt(player, 0xde);
            if (gOv020_PlayerTypes[player] == 1) {
                func_ov020_0224dcf4(player, id, func_ov020_0223bf5c);
            } else {
                func_ov020_0222c5a4(func_ov020_0223bf5c);
            }
            break;
        case 0x142a:
            Ov020_ShowPrompt(player, 0x95);
            if (gOv020_PlayerTypes[player] == 1) {
                func_ov020_0224dcf4(player, id, Ov020_FilterControlExchangeMonster);
            } else {
                func_ov020_0222c5a4(Ov020_FilterControlExchangeMonster);
            }
            break;
        case 0x1544:
        case 0x15f3:
            Ov020_ShowPrompt(player, 0x7b);
            if (gOv020_PlayerTypes[player] == 1) {
                func_ov020_0224dcf4(player, id, Ov020_FilterRequestPlayerMonster);
            } else {
                func_ov020_0222c5a4(Ov020_FilterRequestPlayerMonster);
            }
            break;
        case 0x16df:
            if (gOv020_PlayerTypes[player] == 1) {
                func_ov020_0224dcf4(player, id, func_ov020_0223bfc8);
            } else {
                func_ov020_0222c5a4(func_ov020_0223bfc8);
            }
            break;
        }
        data_ov020_0228204c.requestState++;
        return 0;
    case 1:
        if (Ov020_IsTargetPicked() != 0) {
            data_ov020_02282a4c.unk6c = (u8)data_ov020_0228204c.selectedPlayer
                | ((u8)(data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex) << 8);
            data_ov020_0228204c.requestState++;
            return 0;
        }
        data_ov020_0228204c.requestState--;
        return 0;
    default:
        return 1;
    }
}
