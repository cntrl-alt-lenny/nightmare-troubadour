#include "../game/ov020_position.h"
#include "../game/ov020_dialog.h"

extern int func_ov020_021b7c8c(void);

void func_ov020_0225a684(Ov020Point *out, Ov020Dialog *dialog, int index) {
    Ov020Point point;

    switch (dialog->mode) {
    case 5:
        point.x = ((index % 10) << 4) + 56;
        point.y = (dialog->row << 3) + ((index / 10) << 4) + 8;
        break;
    case 6:
    case 9:
    default:
        if (dialog->mode < 0) {
            point.x = 144 - ((func_ov020_021b7c8c() > 6 ? 6 : func_ov020_021b7c8c()) * 32) / 2 + index * 32;
            point.y = 74;
        } else {
            point.x = index * 24 + 64;
            point.y = dialog->row * 8 + 8;
        }
        break;
    }
    *out = point;
}
