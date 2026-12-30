#include "game/ov000_story.h"

/* 0xa0 bytes */

extern Portrait data_ov000_0225d094[];

int func_ov000_021c25b4(int *args) {
    Ov000_SetExpression(&data_ov000_0225d094[args[1]], args[2]);
    return 1;
}
