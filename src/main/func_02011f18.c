#include "game/shared_scene.h"

typedef struct {
    int unk0;
    int unk4;
    int unk8;
} Entry_020609a8;

/* Three views of one table: each member has its own symbol. */
extern Entry_020609a8 data_020609a8[];
extern Entry_020609a8 data_020609ac[];
extern Entry_020609a8 data_020609b0[];

void func_02011f18(int index) {
    gSharedState.opponentLevel = 0;
    gSharedState.deckIds[0] = data_020609a8[index].unk0;
    gSharedState.deckIds[1] = data_020609ac[index].unk0;
    gSharedState.random = data_020609b0[index].unk0;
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
