#include "game/ov020_ai_filter.h"
#include "../game/ov020_field_selection.h"
#include "../game/ov020_prompt.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_shared.h"
#include "../game/ov020_turn_view.h"

extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern int func_ov020_0223dfb0(int player, int area, int index);
extern int func_ov020_02255098(int kind, int a, int b, int c);

int func_ov020_0223cd44(void) {
    char message[256];
    char templateText[256];
    int player;
    int slot;

    switch (data_ov020_0227d1c0.phase) {
    case 0:
        if (gOv020_PlayerTypes[data_ov020_0227d1c0.player] == 1) {
            func_ov020_0224b90c(data_ov020_0227d1c0.player, data_ov020_0227d1c0.card, func_ov020_0223dfb0);
        } else {
            Ov020_FormatText(templateText, 0xda, Card_GetName(0x13e5));
            Ov020_FormatText(message, (int)templateText, Card_GetName(0x13e7));
            Ov020_ShowPrompt(data_ov020_0227d1c0.player, Ov020_TextMessage(message));
            func_ov020_0222a1bc(func_ov020_0223dfb0);
        }
        data_ov020_0227d1c0.phase++;
        return 0;
    case 1:
        if (Ov020_IsTargetPicked() == 0) {
            return -1;
        }
        player = data_ov020_0227f9cc.selectedPlayer;
        slot = data_ov020_0227f9cc.selectedArea + data_ov020_0227f9cc.selectedIndex;
        func_ov020_02255098(0x28, player, slot, 0);
        data_ov020_0227d1c0.count = 1;
        data_ov020_0227d1c0.unkC[0] = (u8)player | ((u8)slot << 8);
        data_ov020_0227d1c0.phase++;
        return 0;
    case 2:
        if (gOv020_PlayerTypes[data_ov020_0227d1c0.player] == 1) {
            func_ov020_0224b90c(data_ov020_0227d1c0.player, data_ov020_0227d1c0.card, func_ov020_0223dfb0);
        } else {
            Ov020_ShowPrompt(data_ov020_0227d1c0.player, 4);
            func_ov020_0222a1bc(func_ov020_0223dfb0);
        }
        data_ov020_0227d1c0.phase++;
        return 0;
    case 3:
        if (Ov020_IsTargetPicked() != 0) {
            player = data_ov020_0227f9cc.selectedPlayer;
            slot = data_ov020_0227f9cc.selectedArea + data_ov020_0227f9cc.selectedIndex;
            func_ov020_02255098(0x28, player, slot, 0);
            data_ov020_0227d1c0.count = 2;
            data_ov020_0227d1c0.unkC[1] = (u8)player | ((u8)slot << 8);
            return 1;
        }
        data_ov020_0227d1c0.phase = 0;
        func_ov020_02255098(0x29, 0, 0, 0);
        return 0;
    }
    return 0;
}
