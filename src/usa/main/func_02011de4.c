#include "../game/shared_scene.h"

void func_02011de4(int puzzle, int level) {
    gSharedState.opponentLevel = 0;
    gSharedState.duelists[0] = 0;
    gSharedState.duelists[1] = 0x11;
    gSharedState.player = 0;
    gSharedState.firstPlayer = 0;
    gSharedState.controls[0] = 0;
    gSharedState.controls[1] = 1;
    gSharedState.duelType = 3;
    gSharedState.puzzle = puzzle;
    gSharedState.fieldBackground = 0xe;
    gSharedState.unkb90[0] = level;
}
