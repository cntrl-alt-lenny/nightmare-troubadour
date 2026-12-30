#include "../game/ov000_story.h"

extern void func_ov000_021bf78c(Portrait *portrait, u32 expression);


int func_ov000_021c0520(int *args) {
    func_ov000_021bf78c(&data_ov000_022740f4[args[1]], args[2]);
    return 1;
}
