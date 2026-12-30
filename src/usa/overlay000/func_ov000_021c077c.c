#include "../game/ov000_story.h"

typedef unsigned short u16;
typedef unsigned int u32;

extern void func_ov000_021bf840(Portrait *portrait);

void func_ov000_021c077c(void) {
    Portrait *portrait = data_ov000_022740f4;
    u32 i;

    for (i = 0; i < 2; i++, portrait++) {
        func_ov000_021bf840(portrait);
    }
}
