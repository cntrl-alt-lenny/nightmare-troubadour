#include "game/ov020_shared.h"

extern Ov020_0227f858 data_ov020_0227f858;
extern Ov020DuelView data_ov020_0228204c;
extern int func_ov020_02250d90(int player);
extern int func_ov020_02255680(int player, int slot, int arg2);

int func_ov020_02255550(void) {
    int i;
    int player = data_ov020_0228204c.turnPlayer;

    switch (data_ov020_0227f858.substep) {
    case 0:
        if (func_ov020_02250d90(player) != 0) {
            return 0;
        }
        for (i = 0; i <= 4; i++) {
            if (func_ov020_02255680(player, i, 1) != 0) {
                return 0;
            }
        }
        data_ov020_0227f858.substep++;
        return 0;
    default:
        return 1;
    }
}
