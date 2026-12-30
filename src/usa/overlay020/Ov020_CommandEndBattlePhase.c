#include "../game/ov020_command.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_duel_info.h"
#include "../game/ov020_turn_view.h"

extern void func_ov020_021bb56c(int player, int slot, int effectId, int removeAll);
extern void func_ov020_021bb24c(void);

void Ov020_CommandEndBattlePhase(void) {
    u16 removeEffect = gOv020_CommandQueue.current.a;

    if (data_ov020_0227fc6c.linked == 0
        || data_ov020_0227fc6c.turnPlayer == gOv020_DuelInfo.localPlayer) {
        if (removeEffect != 0) {
            func_ov020_021bb56c(data_ov020_0227fc6c.turnPlayer, 11, 0x11ed, 1);
        }
        data_ov020_0227fc6c.battleStep = 12;
        data_ov020_0227fc6c.battleStepState = 0;
    }
    gOv020_Duel.flags &= ~2;
    gOv020_Duel.flags &= ~1;
    func_ov020_021bb24c();
    gOv020_CommandQueue.active = 0;
}
