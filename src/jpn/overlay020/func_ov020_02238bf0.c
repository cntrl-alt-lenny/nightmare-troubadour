#include "../game/ov020_duel.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_request_values.h"
#include "../game/ov020_turn_view.h"

extern void func_ov020_021b6668(int text, int low, int high);

int func_ov020_02238bf0(int player, int effectId, int amount) {
    switch (data_ov020_0227f9cc.requestState) {
    case 0:
        data_ov020_0227f9cc.requestState++;
        return 0;
    case 1:
        switch (effectId) {
        case 0x14be:
            if (gOv020_PlayerTypes[player] == 1) {
                data_ov020_0227f9cc.dialogResult = amount;
            } else {
                func_ov020_021b6668(0x12d, 0x12f, amount);
            }
            break;
        case 0x159a:
            if (gOv020_PlayerTypes[player] == 1) {
                data_ov020_0227f9cc.dialogResult = Ov020_Random(4) + 4;
            } else {
                func_ov020_021b6668(0x118, 0x130, 12);
            }
            break;
        case 0x1766:
            if (gOv020_PlayerTypes[player] == 1) {
                data_ov020_0227f9cc.dialogResult = 1;
            } else {
                func_ov020_021b6668(0x12d, 0x12e, (gOv020_Duel.players[player & 1].lifePoints - 1) / 1000);
            }
            break;
        }
        data_ov020_0227f9cc.requestState++;
        return 0;
    default:
        data_ov020_022803cc.replyValues[0] = data_ov020_0227f9cc.dialogResult;
        return 1;
    }
}
