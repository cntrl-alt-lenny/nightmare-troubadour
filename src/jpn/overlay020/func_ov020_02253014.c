#include "../game/ov020_shared.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_CanStillEnterBattlePhase(int player);
extern int func_ov020_02230db8(int player);
extern int func_ov020_02246bb4(int player, int slot);
extern int func_ov020_0224f224(int player);
extern void func_ov020_0221ea74(int event, u32 details);
extern int Ov020_RunBattleStep(int player);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

int func_ov020_02253014(void) {
    int player = data_ov020_0227f9cc.turnPlayer;

    switch (data_ov020_0227d1d8.substep) {
    case 0:
        if (!Ov020_CanStillEnterBattlePhase(player)) {
            return 1;
        }
        if (func_ov020_02230db8(player)) {
            if (!func_ov020_02246bb4(player, 0)) {
                return 1;
            }
            if (func_ov020_0224f224(player)) {
                return 0;
            }
        }
        data_ov020_0227f9cc.battleStep = 0;
        data_ov020_0227f9cc.battleStepState = 0;
        data_ov020_0227d1d8.substep++;
        break;
    case 1:
        func_ov020_0221ea74(3, 0);
        data_ov020_0227d1d8.substep++;
        break;
    case 2:
        if (Ov020_RunBattleStep(player)) {
            data_ov020_0227d1d8.substep++;
        }
        break;
    case 3:
        Ov020_QueueCommand((player ? 0x8000 : 0) | 0xf, 0, 0, 0);
        return 1;
    }
    return 0;
}
