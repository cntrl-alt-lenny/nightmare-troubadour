/* A negative action leaves the button as it is. */
#include "../game/ov020_shared.h"

void func_ov020_022686b4(Ov020_022834ac *menu, int button, int action) {
    if (action < 0) {
        return;
    }
    if (action != menu->actions[button]) {
        menu->actions[button] = action;
    }
}
