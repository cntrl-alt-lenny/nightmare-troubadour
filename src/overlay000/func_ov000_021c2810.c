#include "game/ov000_story.h"

typedef unsigned short u16;
typedef unsigned int u32;

extern void func_ov000_021c18d4(Portrait *portrait);

void func_ov000_021c2810(void) {
    Portrait *portrait = data_ov000_0225d094;
    u32 i;

    for (i = 0; i < 2; i++, portrait++) {
        func_ov000_021c18d4(portrait);
    }
}
