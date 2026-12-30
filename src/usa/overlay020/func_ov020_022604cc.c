#include "../game/ov020_dialog.h"
#include "../game/ov020_position.h"

void func_ov020_022604cc(Ov020Point *out, Ov020DialogButton *button) {
    Ov020Point centre;
    int width = button->label < 14 ? 0x30 : 0x20;

    centre.x = button->x * 8 + width / 2;
    centre.y = button->y * 8 + 16;
    *out = centre;
}
