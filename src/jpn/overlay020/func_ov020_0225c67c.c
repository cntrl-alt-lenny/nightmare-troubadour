#include "../game/ov020_dialog.h"

int func_ov020_0225c67c(Ov020Dialog *dialog) {
    switch (dialog->mode) {
    case 0xc:
    case 0x20:
        return 0;
    }
    return dialog->active;
}
