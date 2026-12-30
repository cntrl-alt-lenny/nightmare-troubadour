#include "../game/ov020_board.h"
#include "../game/ov020_duel_info.h"
#include "../game/shared_scene.h"

extern void func_ov020_02257080(Ov020HandView *hand);
extern void func_ov020_02258484(Ov020PileView *pile);
extern void func_ov020_0225686c(Ov020BoardCard *card);

void func_ov020_022639c8(Ov020BoardEntries *entries) {
    int i, j;
    int k;
    Ov020PileView *pile;

    for (i = 0; i < 2; i++) {
        func_ov020_02257080(&entries->hands[i]);
    }
    for (k = 0; k < 2; k++) {
        j = 0;
        pile = entries->piles[gOv020_DuelInfo.localPlayer ^ k];
        for (; j < 4; j++, pile++) {
            func_ov020_02258484(pile);
        }
    }
    for (i = 0; i < 2; i++) {
        if (gSharedState.frame & 8) {
            for (j = 0; j < 5; j++) {
                func_ov020_0225686c(&entries->extra[i][j]);
            }
        }
        for (j = 0; j <= 10; j++) {
            func_ov020_0225686c(&entries->field[i][j]);
        }
    }
}
