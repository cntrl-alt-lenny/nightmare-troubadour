#include "../game/ov020_command.h"
#include "../game/ov020_duel_info.h"
#include "../game/ov020_duel_link.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_IsScreenCommandBusy(int kind);
extern int func_ov020_021b9014(void);

int func_ov020_021c7a0c(int player) {
    if (gOv020_CommandQueue.active != 0 || gOv020_CommandQueue.count != 0) {
        return 0;
    }
    if (gOv020_PlayerTypes[player] == 1) {
        if (data_ov020_0227f9cc.turnPlayer == player && data_ov020_0227f9cc.linkEnded != 0 &&
                data_ov020_0227f9cc.turnStep == 3) {
            return 1;
        }
        return 0;
    }
    if (player == gOv020_DuelInfo.localPlayer) {
        if (data_ov020_0227f9cc.selectionKind != 0 || Ov020_IsScreenCommandBusy(0x31) != 0) {
            return 1;
        }
        return 0;
    }
    if (data_ov020_0227d8b0.reply.unk300_5 == 0) {
        if (func_ov020_021b9014() != 0) {
            return 1;
        }
    }
    return 0;
}
