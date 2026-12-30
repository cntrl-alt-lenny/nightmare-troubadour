#include "../game/ov020_card_tables.h"

/* gOv020_AreaActions[0].run: the original has the address of this member. */
typedef struct {
    AreaActionRun *run;
    int pad4[3];
} AreaActionFunction;

extern const AreaActionFunction data_ov020_0227a1dc[];

void func_ov020_02229bec(int player, int card) {
    unsigned int i;

    for (i = 0; i < 11; i++) {
        if (card == gOv020_AreaActions[i].card) {
            data_ov020_0227a1dc[i].run(player, card);
            return;
        }
    }
}
