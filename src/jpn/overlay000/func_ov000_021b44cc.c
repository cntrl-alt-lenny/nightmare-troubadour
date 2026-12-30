#include "../game/ov000_core.h"

typedef unsigned char u8;

void func_ov000_021b44cc(Ov000Button *button, int animation, int frame) {
    button->animation = animation;
    button->frame = frame;
}
