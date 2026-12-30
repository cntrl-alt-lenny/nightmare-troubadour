#include "../game/ov000_story.h"

typedef unsigned short u16;
typedef unsigned int u32;

extern void func_ov000_021bf744(Portrait *portrait);

void func_ov000_021c0680(void) {
    Portrait *portrait = data_ov000_02271f14;
    u32 i;

    for (i = 0; i < 2; i++, portrait++) {
        func_ov000_021bf744(portrait);
    }
}
