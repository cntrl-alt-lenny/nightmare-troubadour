#include "game/main_shared.h"
#include "game/ov000_shared.h"

void func_ov000_021c0a04(void) {
    Ov000_0225cf5c *story = &data_ov000_0225cf5c;
    TextState *text;

    if (!(data_02094c60.unk44 & 1) && !Touch_IsPressed()) {
        return;
    }
    text = &story->unk74;
    if (story->waitsForKey && !story->hurry) {
        if (Text_IsFull(text) || Text_IsFinished(text)) {
            Sound_PlayEffect(0x4c, -1, 0, 1);
        }
    }
    story->hurry = 1;
    if (Text_IsFinished(&story->unk74)) {
        story->waitsForKey = 0;
    }
}
