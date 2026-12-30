#include "../game/shared_scene.h"

typedef struct {
    int unk0;
    int unk4;
    int unk8;
} Entry_020609a8;

/* Three views of one table: each member has its own symbol. */
extern Entry_020609a8 data_0205fc7c[];
extern Entry_020609a8 data_0205fc80[];
extern Entry_020609a8 data_0205fc84[];

void func_02011d10(int index) {
    gSharedState.opponentLevel = 0;
    gSharedState.deckIds[0] = data_0205fc7c[index].unk0;
    gSharedState.deckIds[1] = data_0205fc80[index].unk0;
    gSharedState.random = data_0205fc84[index].unk0;
    gSharedState.player = 0;
    gSharedState.firstPlayer = 0;
    gSharedState.controls[0] = 1;
    gSharedState.controls[1] = 1;
    gSharedState.duelType = 1;
    gSharedState.gameNumber = 2;
    gSharedState.gamesWon[0] = 1;
    gSharedState.gamesWon[1] = 1;
    gSharedState.fieldBackground = 9;
}
