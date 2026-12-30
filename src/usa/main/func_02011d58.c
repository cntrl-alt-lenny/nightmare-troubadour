#include "../game/shared_scene.h"

typedef struct {
    int unk0;
    int unk4;
    int unk8;
} Entry_020609a8;

/* Three views of one table: each member has its own symbol. */
extern Entry_020609a8 data_0205fcbc[];
extern Entry_020609a8 data_0205fcc0[];
extern Entry_020609a8 data_0205fcc4[];

void func_02011d58(int index) {
    gSharedState.opponentLevel = 0;
    gSharedState.deckIds[0] = data_0205fcbc[index].unk0;
    gSharedState.deckIds[1] = data_0205fcc0[index].unk0;
    gSharedState.random = data_0205fcc4[index].unk0;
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
