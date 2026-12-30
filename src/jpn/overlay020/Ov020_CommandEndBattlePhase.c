#include "../game/ov020_command.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_duel_info.h"
#include "../game/ov020_turn_view.h"

extern void func_ov020_021bb428(int player, int slot, int effectId, int removeAll);
extern void func_ov020_021bb108(void);

void Ov020_CommandEndBattlePhase(void) {
    u16 removeEffect = gOv020_CommandQueue.current.a;

    if (data_ov020_0227f9cc.linked == 0
        || data_ov020_0227f9cc.turnPlayer == gOv020_DuelInfo.localPlayer) {
        if (removeEffect != 0) {
            func_ov020_021bb428(data_ov020_0227f9cc.turnPlayer, 11, 0x11ed, 1);
        }
        data_ov020_0227f9cc.battleStep = 12;
        data_ov020_0227f9cc.battleStepState = 0;
    }
    gOv020_Duel.flags &= ~2;
    gOv020_Duel.flags &= ~1;
    func_ov020_021bb108();
    gOv020_CommandQueue.active = 0;
}
