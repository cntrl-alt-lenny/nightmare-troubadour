#include "../game/ov020_command.h"
#include "../game/ov020_duel.h"

extern void func_ov020_021bb108(void);

void Ov020_CommandEndBattleCalculation(void) {
    gOv020_Duel.flags &= ~1;
    func_ov020_021bb108();
    COMMAND_QUEUE.active = 0;
}
