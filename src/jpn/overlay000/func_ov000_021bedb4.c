#include "../game/ov000_shared.h"

void func_ov000_021bedb4(void) {
    Ov000_0225cf5c *story = &data_ov000_02271ddc;

    if (story->callback3c == 0) {
        return;
    }
    story->callback3c();
}
