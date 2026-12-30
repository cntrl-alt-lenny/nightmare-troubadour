#include "game/ov020_ai_filter.h"
#include "../game/ov020_field_selection.h"
#include "../game/ov020_prompt.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_shared.h"
#include "../game/ov020_turn_view.h"

extern int func_ov020_02255320(int kind, int a, int b, int c);
extern int func_ov020_0223e984(int player, int area, int index);

int func_ov020_0223d568(void) {
    switch (data_ov020_0227d460.phase) {
    case 0:
        if (gOv020_PlayerTypes[data_ov020_0227d460.player] == 1) {
            func_ov020_0224bb94(data_ov020_0227d460.player, data_ov020_0227d460.card, func_ov020_0223e984);
        } else {
            Ov020_ShowPrompt(data_ov020_0227d460.player, 0x12);
            func_ov020_0222a444(func_ov020_0223e984);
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
