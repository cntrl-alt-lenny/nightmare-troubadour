#include "../game/scene2d.h"

int func_02000b40(TextState *text) {
    if (text->rest == 0) {
        return 1;
    }
    if (text->delayLeft-- == 0) {
        text->delayLeft = text->delay;
        if (text->draw != 0) {
            text->draw(text, text->rest, text->tiles, text->startX, text->y, text->size);
            text->unk20_0 = text->x - text->startX;
        }
    }
    return *text->rest == 0;
}
