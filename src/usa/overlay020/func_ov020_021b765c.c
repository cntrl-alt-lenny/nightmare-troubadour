#include "../game/ov020_duel_info.h"
#include "../game/ov020_turn_view.h"

extern void func_ov020_021b7874(void);
extern void func_ov020_021b69a4(char *script, ...);

int func_ov020_021b765c(char *script) {
    func_ov020_021b7874();
    data_ov020_0227fc6c.puzzle = 1;
    gOv020_DuelInfo.randomSeed = 0;
    gOv020_DuelInfo.localPlayer = 0;
    gOv020_DuelInfo.playerType[0] = 0;
    gOv020_DuelInfo.playerType[1] = 1;
    gOv020_DuelInfo.startingPlayer = 0;
    data_ov020_0227fc6c.turnCount = 9;
    data_ov020_0227fc6c.randomSeed = 0;
    data_ov020_0227fc6c.turnPlayer = 0;
    func_ov020_021b69a4(script);
    return 1;
}
