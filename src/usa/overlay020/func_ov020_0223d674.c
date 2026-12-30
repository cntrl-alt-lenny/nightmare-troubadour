#include "game/ov020_ai_filter.h"
#include "../game/ov020_field_selection.h"
#include "../game/ov020_prompt.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_shared.h"
#include "../game/ov020_turn_view.h"

extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern int func_ov020_02255320(int kind, int a, int b, int c);
extern int func_ov020_0223eb64(int player, int area, int index);

int func_ov020_0223d674(void) {
    char message[256];
    char buffer[256];

    switch (data_ov020_0227d460.phase) {
    case 0:
        if (gOv020_PlayerTypes[data_ov020_0227d460.player] == 1) {
            func_ov020_0224bb94(data_ov020_0227d460.player, data_ov020_0227d460.card, func_ov020_0223eb64);
        } else {
            Ov020_FormatText(buffer, 0xd1, Card_GetName(data_ov020_0227d460.card));
            Ov020_FormatText(message, (int)buffer, Card_GetName(0x10bc));
            Ov020_ShowPrompt(data_ov020_0227d460.player, Ov020_TextMessage(message));
            func_ov020_0222a444(func_ov020_0223eb64);
        }
        data_ov020_0227d460.phase++;
        return 0;
    case 1: {
        int player;
        int slot;
        if (!Ov020_IsTargetPicked()) {
            return -1;
        }
        player = data_ov020_0227fc6c.selectedPlayer;
        slot = data_ov020_0227fc6c.selectedArea + data_ov020_0227fc6c.selectedIndex;
        func_ov020_02255320(0x28, player, slot, 0);
        data_ov020_0227d460.count = 1;
        data_ov020_0227d460.unkC[0] = (u8)player | ((u8)slot << 8);
        return 1;
    }
    }
    return 0;
}
