#include "../game/ov020_duel_info.h"
#include "../game/ov020_turn_view.h"

/* Pairs of shorts; the second of each pair is reached through its own symbol. */
extern short data_ov020_0227b228[][2];
extern short data_ov020_0227b22a[][2];
extern int func_ov020_022605e0(int bonus);

int func_ov020_0226051c(int bonus) {
    int count;
    int factor;

    switch (gOv020_DuelInfo.winner) {
    case 1:
        if (data_ov020_0227f9cc.puzzle != 0 && bonus > 0) {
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
    count = func_ov020_022605e0(bonus);
    if (count >= data_ov020_0227b228[bonus][0]) {
        factor = data_ov020_0227b22a[bonus][0];
        factor = factor > 0 ? count * factor : count / -factor;
        return factor;
    }
    return 0;
}
