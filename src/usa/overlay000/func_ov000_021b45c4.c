#include "../game/ov000_core.h"

typedef unsigned char u8;

void func_ov000_021b45c4(Ov000Button *button, int (*draw)(Ov000Button *button)) {
    button->draw = draw;
}
