#include "../game/ov020_shared.h"
#include "../game/ov020_turn_view.h"

extern int func_ov020_0224ec14(int player);
extern int func_ov020_02253504(int player, int slot, int arg2);

int func_ov020_0225346c(void) {
    int i;
    int player = data_ov020_0227fc6c.turnPlayer;

    switch (data_ov020_0227d478.substep) {
    case 0:
        if (func_ov020_0224ec14(player) != 0) {
            return 0;
        }
        for (i = 0; i <= 4; i++) {
            if (func_ov020_02253504(player, i, 0) != 0) {
                return 0;
            }
        }
        data_ov020_0227d478.substep++;
        return 0;
    default:
        return 1;
    }
}
