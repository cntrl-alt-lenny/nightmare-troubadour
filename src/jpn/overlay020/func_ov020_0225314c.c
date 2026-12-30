#include "../game/ov020_shared.h"
#include "../game/ov020_turn_view.h"

extern int func_ov020_0224e98c(int player);
extern int func_ov020_0225327c(int player, int slot, int arg2);

int func_ov020_0225314c(void) {
    int i;
    int player = data_ov020_0227f9cc.turnPlayer;

    switch (data_ov020_0227d1d8.substep) {
    case 0:
        if (func_ov020_0224e98c(player) != 0) {
            return 0;
        }
        for (i = 0; i <= 4; i++) {
            if (func_ov020_0225327c(player, i, 1) != 0) {
                return 0;
            }
        }
        data_ov020_0227d1d8.substep++;
        return 0;
    default:
        return 1;
    }
}
