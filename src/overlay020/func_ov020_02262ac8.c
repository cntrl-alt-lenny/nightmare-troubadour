#include "game/ov020_duel_info.h"
#include "game/ov020_turn_view.h"

/* Pairs of shorts; the second of each pair is reached through its own symbol. */
extern short data_ov020_0227d84c[][2];
extern short data_ov020_0227d84e[][2];
extern int func_ov020_02262b8c(int bonus);

int func_ov020_02262ac8(int bonus) {
    int count;
    int factor;

    switch (gOv020_DuelInfo.winner) {
    case 1:
        if (data_ov020_0228204c.puzzle != 0 && bonus > 0) {
            return 0;
        }
        break;
    case 2:
    case 3:
        if (bonus > 5) {
            return 0;
        }
        break;
    }
    count = func_ov020_02262b8c(bonus);
    if (count >= data_ov020_0227d84c[bonus][0]) {
        factor = data_ov020_0227d84e[bonus][0];
        factor = factor > 0 ? count * factor : count / -factor;
        return factor;
    }
    return 0;
}
