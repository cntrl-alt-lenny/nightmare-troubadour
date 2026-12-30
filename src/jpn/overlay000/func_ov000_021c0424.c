#include "../game/ov000_story.h"

extern void func_ov000_021bf690(Portrait *portrait, u32 expression);


int func_ov000_021c0424(int *args) {
    func_ov000_021bf690(&data_ov000_02271f14[args[1]], args[2]);
    return 1;
}
