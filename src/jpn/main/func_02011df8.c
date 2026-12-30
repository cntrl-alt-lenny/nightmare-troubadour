#include "../game/shared_scene.h"

extern int func_02012a44(int arg0, int arg1);

void func_02011df8(int duelist, int duelType, int value) {
    int deck = func_02012a44(duelist, 1);
    gSharedState.opponentLevel = 0;
    gSharedState.deckIds[0] = 0;
    gSharedState.deckIds[1] = deck;
    gSharedState.player = 0;
    gSharedState.firstPlayer = 2;
    gSharedState.controls[0] = 0;
    gSharedState.controls[1] = 1;
    gSharedState.random = 0;
    gSharedState.duelType = duelType;
    gSharedState.fieldBackground = value;
}
