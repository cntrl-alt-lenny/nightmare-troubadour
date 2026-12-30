#include "game/ov020_command.h"
#include "game/ov020_duel.h"
#include "game/ov020_duel_info.h"
#include "game/ov020_turn_view.h"

extern void func_ov020_021c0aac(int player, int slot);

void Ov020_CommandNegateAttack(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int slot = gOv020_CommandQueue.current.a;

    if (data_ov020_0228204c.linked == 0
        || data_ov020_0228204c.turnPlayer == gOv020_DuelInfo.localPlayer) {
        data_ov020_0228204c.battleStep = 11;
        data_ov020_0228204c.battleStepState = 0;
    }
    func_ov020_021c0aac(player, slot);
    gOv020_Duel.flags &= ~2;
    gOv020_CommandQueue.active = 0;
}
