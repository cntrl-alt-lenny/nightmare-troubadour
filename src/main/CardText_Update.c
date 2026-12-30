#include "game/card_text.h"

int CardText_Update(void) {
    if (gCardText.visible == 0) {
        return 0;
    }
    gCardText.description.rest++;
    if (gCardText.icon != 0) {
        gCardText.scroll++;
        if (gCardText.scroll >= gCardText.nameWidth + 0x60) {
            gCardText.scroll = 0;
        }
    }
    return 1;
}
