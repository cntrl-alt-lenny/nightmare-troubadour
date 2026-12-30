#include "../game/ov020_duel_info.h"
#include "../game/ov020_turn_view.h"

extern void func_ov020_021b7774(void);
extern void func_ov020_021b68a4(char *script, ...);

int func_ov020_021b755c(char *script) {
    func_ov020_021b7774();
    data_ov020_0227f9cc.puzzle = 1;
    gOv020_DuelInfo.randomSeed = 0;
    gOv020_DuelInfo.localPlayer = 0;
    gOv020_DuelInfo.playerType[0] = 0;
    gOv020_DuelInfo.playerType[1] = 1;
    gOv020_DuelInfo.startingPlayer = 0;
    data_ov020_0227f9cc.turnCount = 9;
    data_ov020_0227f9cc.randomSeed = 0;
    data_ov020_0227f9cc.turnPlayer = 0;
    func_ov020_021b68a4(script);
    return 1;
}
