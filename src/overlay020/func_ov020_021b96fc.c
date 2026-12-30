#include "game/ov020_duel_info.h"
#include "game/ov020_turn_view.h"

extern void func_ov020_021b9914(void);
extern void func_ov020_021b8a44(char *script, ...);

int func_ov020_021b96fc(char *script) {
    func_ov020_021b9914();
    data_ov020_0228204c.puzzle = 1;
    gOv020_DuelInfo.randomSeed = 0;
    gOv020_DuelInfo.localPlayer = 0;
    gOv020_DuelInfo.playerType[0] = 0;
    gOv020_DuelInfo.playerType[1] = 1;
    gOv020_DuelInfo.startingPlayer = 0;
    data_ov020_0228204c.turnCount = 9;
    data_ov020_0228204c.randomSeed = 0;
    data_ov020_0228204c.turnPlayer = 0;
    func_ov020_021b8a44(script);
    return 1;
}
