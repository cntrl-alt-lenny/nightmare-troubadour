#include "../game/ov020_chain_state.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_turn_view.h"

extern int func_ov020_021ee00c(int player, int index, Ov020Effect *other);
extern int func_ov020_0222a4d8(int player, int area);
extern int func_ov020_0222a4a8(int player, int area);
extern int Ov020_CanActivateSlotAgainstEffect(int player, int side, int slot, Ov020Effect *other);

int func_ov020_0222a614(int player, int area, u32 index) {
    int actions = 0;
    u32 i;

    switch (area) {
    case 11:
        if (index >= gOv020_HandCounts[player & 1].value) {
            return 0;
        }
        if (data_ov020_0227fc6c.selectionPlayer == player) {
            if (func_ov020_021ee00c(player, index, 0)) {
                actions |= 8;
            }
        }
        break;
    case 12:
    case 13:
    case 14:
    case 15:
        actions |= func_ov020_0222a4d8(player, area);
        if (data_ov020_0227fc6c.selectionPlayer == player) {
            for (i = 0; i < gOv020_Chain.eventCount; i++) {
                if (gOv020_Chain.events[i] <= 5) {
                    actions |= func_ov020_0222a4a8(player, area);
                    break;
                }
            }
        }
        break;
    default:
        if (Ov020_CanActivateSlotAgainstEffect(data_ov020_0227fc6c.selectionPlayer, player, area + index, 0)) {
            actions |= 8;
        }
        break;
    }
    return actions;
}
