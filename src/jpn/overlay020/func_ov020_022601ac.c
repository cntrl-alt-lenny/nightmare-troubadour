#include "../game/ov020_dialog.h"

void func_ov020_022601ac(Ov020DialogButton *button) {
    if (button->active == 0) {
        return;
    }
    button->highlight = 0;
    if (button->label >= 15) {
        if (button->pressTicks == 16) {
            button->pressTicks = 0;
        }
    }
    if (button->pressTicks == 0) {
        return;
    }
    button->pressTicks = (button->pressTicks + 1) % 17;
}
