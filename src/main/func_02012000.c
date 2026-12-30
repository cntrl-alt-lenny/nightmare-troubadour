#include "game/shared_scene.h"

extern int func_02012c4c(int arg0, int arg1);

void func_02012000(int duelist, int duelType, int value) {
    int deck = func_02012c4c(duelist, 1);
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
