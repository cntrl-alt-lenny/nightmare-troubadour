#include "game/ov020_ai_filter.h"
#include "../game/ov020_field_selection.h"
#include "../game/ov020_prompt.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_request_values.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_CountTributableMonstersExcept(int tributingPlayer, int excludeKey);
extern int Ov020_IsTargetPicked(void);
extern int Ov020_TributeOwnSlot(int player, int slot);
extern int func_ov020_0223a03c(int player, int area, int index);

int func_ov020_02239e54(int player, int excludeKey, int count) {
    switch (data_ov020_0227f9cc.requestState) {
    case 0:
        if (Ov020_CountTributableMonstersExcept(player, excludeKey) == 0) {
            return 1;
        }
        data_ov020_022803cc.replyValues[1] = count;
        data_ov020_022803cc.replyValues[2] = excludeKey;
        data_ov020_0227f9cc.requestState++;
        return 0;
    case 1:
        Ov020_ShowPrompt(player, 0x12);
        data_ov020_0227f9cc.requestState++;
        return 0;
    case 2:
        if (gOv020_PlayerTypes[player] == 1) {
            func_ov020_0224b90c(player, 1, func_ov020_0223a03c);
        } else {
            func_ov020_0222a1bc(func_ov020_0223a03c);
        }
        data_ov020_0227f9cc.requestState++;
        return 0;
    case 3:
        if (Ov020_IsTargetPicked() == 0) {
            data_ov020_0227f9cc.requestState = 1;
            return 0;
        }
        data_ov020_022803cc.replyValues[0] = (u8)data_ov020_0227f9cc.selectedPlayer |
                ((u8)(data_ov020_0227f9cc.selectedArea + data_ov020_0227f9cc.selectedIndex) << 8);
        data_ov020_0227f9cc.requestState++;
        return 0;
    case 4:
        if (count != 0) {
            Ov020_TributeOwnSlot((u8)data_ov020_022803cc.replyValues[0], (u8)(data_ov020_022803cc.replyValues[0] >> 8));
        }
        if (data_ov020_022803cc.replyValues[1] > 1) {
            data_ov020_022803cc.replyValues[1]--;
            data_ov020_0227f9cc.requestState = 2;
            return 0;
        }
        data_ov020_0227f9cc.requestState++;
        return 0;
    }
    return 1;
}
