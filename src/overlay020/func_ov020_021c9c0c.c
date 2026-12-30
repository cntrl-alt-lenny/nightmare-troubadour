#include "game/ov020_command.h"
#include "game/ov020_duel_info.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u8 pad0[0x300];
    u32 unk300_0 : 5;
    u32 unk300_5 : 1;
    u32 unk300_6 : 26;
} Unk_0227ff30;

extern Unk_0227ff30 data_ov020_0227ff30;

extern int Ov020_IsScreenCommandBusy(int kind);
extern int func_ov020_021bb1f8(void);

int func_ov020_021c9c0c(int player) {
    if (gOv020_CommandQueue.active != 0 || gOv020_CommandQueue.count != 0) {
        return 0;
    }
    if (gOv020_PlayerTypes[player] == 1) {
        if (data_ov020_0228204c.turnPlayer == player && data_ov020_0228204c.linkEnded != 0 &&
                data_ov020_0228204c.turnStep == 3) {
            return 1;
        }
        return 0;
    }
    if (player == gOv020_DuelInfo.localPlayer) {
        if (data_ov020_0228204c.selectionKind != 0 || Ov020_IsScreenCommandBusy(0x31) != 0) {
            return 1;
        }
        return 0;
    }
    if (data_ov020_0227ff30.unk300_5 == 0) {
        if (func_ov020_021bb1f8() != 0) {
            return 1;
        }
    }
    return 0;
}
