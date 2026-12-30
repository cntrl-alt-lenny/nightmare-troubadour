#include "../game/ov020_duel_info.h"
#include "../game/ov020_turn_view.h"

/* Pairs of shorts; the second of each pair is reached through its own symbol. */
extern short data_ov020_0227b4bc[][2];
extern short data_ov020_0227b4be[][2];
extern int func_ov020_02260874(int bonus);

int func_ov020_022607b0(int bonus) {
    int count;
    int factor;

    switch (gOv020_DuelInfo.winner) {
    case 1:
        if (data_ov020_0227fc6c.puzzle != 0 && bonus > 0) {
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
    count = func_ov020_02260874(bonus);
    if (count >= data_ov020_0227b4bc[bonus][0]) {
        factor = data_ov020_0227b4be[bonus][0];
        factor = factor > 0 ? count * factor : count / -factor;
        return factor;
    }
    return 0;
}
