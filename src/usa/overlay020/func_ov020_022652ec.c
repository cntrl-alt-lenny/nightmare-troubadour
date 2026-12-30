#include "../game/sprite_cell.h"
#include "nnsys/g2d.h"
#include "../game/ov020_oam.h"
#include "../game/save.h"

typedef struct {
    char pad0[0x584];
    int opponentWait;
} Ov020BoardMarkers;

void func_ov020_022652ec(Ov020BoardMarkers *self) {
    Sprite sprite;
    int frame, x, tile;

    frame = self->opponentWait;
    if (frame <= 30) {
        return;
    }
    tile = (0x9f00 + ((frame / 32 % 4) << 10)) / 128;
    x = 224 - (gSave.unk4_3 ? 48 : 0);
    sprite.attr01 = ((x & 0x1ff) << 16) | 0x80002000;
    sprite.attr2 = tile | 0x3000;
    NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
}
