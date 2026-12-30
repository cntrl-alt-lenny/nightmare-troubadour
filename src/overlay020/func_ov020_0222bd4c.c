#include "game/ov020_card_tables.h"

/* gOv020_AreaActions[0].run: the original has the address of this member. */
typedef struct {
    AreaActionRun *run;
    int pad4[3];
} AreaActionFunction;

extern const AreaActionFunction data_ov020_0227c56c[];

void func_ov020_0222bd4c(int player, int card) {
    unsigned int i;

    for (i = 0; i < 11; i++) {
        if (card == gOv020_AreaActions[i].card) {
            data_ov020_0227c56c[i].run(player, card);
            return;
        }
    }
}
