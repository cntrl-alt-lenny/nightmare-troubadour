#include "../game/ov020_dialog.h"
#include "../game/sprite_cell.h"
#include "nnsys/g2d.h"
#include "../game/ov020_oam.h"

void func_ov020_0225a284(Ov020Slider *slider) {
    Sprite sprite;

    if (!slider->shown) {
        return;
    }
    sprite.attr01 = 0x80006400;
    sprite.attr2 = 0x5000;
    {
        int y = slider->y + 4;
        int offset;
        int x;

        if (slider->dragPart == 3) {
            offset = slider->thumbOffset;
        } else {
            offset = ((slider->trackLength - slider->thumbSize) * (slider->top - slider->min) +
                      (slider->max - slider->min) / 2) / (slider->max - slider->min);
        }
        x = slider->x + slider->border;
        x = x + offset - 1;
        sprite.attr01 = (sprite.attr01 & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
    }
    sprite.attr2 = (sprite.attr2 & ~0x3ff) | ((0xe180 + (slider->grabOffset != -1) * 0x200) / 128);
    NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
    {
        int y = slider->y + 4;
        int x = slider->x;

        sprite.attr01 = (sprite.attr01 & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
    }
    sprite.attr2 = (sprite.attr2 & ~0x3ff) | ((0xe580 + (slider->pressed == -1) * 0x200) / 128);
    NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
    {
        int y = slider->y + 4;
        int x = slider->trackLength + (slider->x + slider->border) - 2;

        sprite.attr01 = (sprite.attr01 & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
    }
    sprite.attr2 = (sprite.attr2 & ~0x3ff) | ((0xe980 + (slider->pressed == 1) * 0x200) / 128);
    NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
}
