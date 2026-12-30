#include "game/ov000_story.h"

/* Each portrait occupies 0xa0 bytes in EUR and 0x88 in USA and JPN. */

int func_ov000_021c25b4(int *args) {
    Ov000_SetExpression(&data_ov000_0225d094[args[1]], args[2]);
    return 1;
}
