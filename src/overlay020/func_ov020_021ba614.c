#include "game/ov020_duel_info.h"
#include "game/ov020_shared.h"

typedef struct {
    u8 pad0[0xfa4];
    int unkFA4;
} Unk_0228104c;

extern Ov020DuelView data_ov020_0228204c;
extern Unk_0228104c data_ov020_0228104c;

extern int func_ov020_021ba6e4(int player);

int func_ov020_021ba614(void) {
    int localResult, otherResult;

    if (data_ov020_0228204c.linked != 0) {
        if (data_ov020_0228204c.turnPlayer == (gOv020_DuelInfo.localPlayer ^ 1)) {
            return 0;
        }
    }
    localResult = func_ov020_021ba6e4(gOv020_DuelInfo.localPlayer);
    otherResult = func_ov020_021ba6e4(gOv020_DuelInfo.localPlayer ^ 1);
    if (localResult != 0 || otherResult != 0 || data_ov020_0228104c.unkFA4 != 0) {
        if (localResult > otherResult) {
            data_ov020_0228204c.winner = 1;
        } else if (localResult < otherResult) {
            data_ov020_0228204c.winner = 2;
        } else {
            data_ov020_0228204c.winner = 3;
        }
        data_ov020_0228104c.unkFA4 = 1;
        return 1;
    }
    return 0;
}
