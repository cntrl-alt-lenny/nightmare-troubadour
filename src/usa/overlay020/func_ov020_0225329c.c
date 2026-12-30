#include "../game/ov020_shared.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_CanStillEnterBattlePhase(int player);
extern int func_ov020_02231040(int player);
extern int func_ov020_02246e3c(int player, int slot);
extern int func_ov020_0224f4ac(int player);
extern void func_ov020_0221ecfc(int event, u32 details);
extern int Ov020_RunBattleStep(int player);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

int func_ov020_0225329c(void) {
    int player = data_ov020_0227fc6c.turnPlayer;

    switch (data_ov020_0227d478.substep) {
    case 0:
        if (!Ov020_CanStillEnterBattlePhase(player)) {
            return 1;
        }
        if (func_ov020_02231040(player)) {
            if (!func_ov020_02246e3c(player, 0)) {
                return 1;
            }
            if (func_ov020_0224f4ac(player)) {
                return 0;
            }
        }
        data_ov020_0227fc6c.battleStep = 0;
        data_ov020_0227fc6c.battleStepState = 0;
        data_ov020_0227d478.substep++;
        break;
    case 1:
        func_ov020_0221ecfc(3, 0);
        data_ov020_0227d478.substep++;
        break;
    case 2:
        if (Ov020_RunBattleStep(player)) {
            data_ov020_0227d478.substep++;
        }
        break;
    case 3:
        Ov020_QueueCommand((player ? 0x8000 : 0) | 0xf, 0, 0, 0);
        return 1;
    }
    return 0;
}
