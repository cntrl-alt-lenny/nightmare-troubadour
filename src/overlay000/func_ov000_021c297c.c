#include "game/ov000_story.h"

/* 0xa0 bytes */

int func_ov000_021c297c(void) {
    int i;
    Portrait *portrait = data_ov000_0225d094;

    for (i = 0; i < 2; i++, portrait++) {
        portrait->animated = 0;
        portrait->shown = 0;
        func_ov000_021c1894(portrait);
    }
    return 1;
}
