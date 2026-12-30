#include "../game/ov020_status.h"
#include "../game/ov020_oam.h"
#include "../game/card_text.h"

void Ov020_DrawResultLabel(int x, int y, int tileOffset, int palette) {
    Ov020StatusSprite sprite;
    int i;
    int init = 0x80004000;

    sprite.attr = init;
    sprite.tile = palette << 12;
    for (i = 0; i < 4; i++) {
        sprite.attr = (sprite.attr & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
        sprite.tile = (sprite.tile & (init >> 21)) | ((tileOffset + i * 0x100) / 128);
        NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
        x += 0x20;
    }
}
