#include "game/main_shared.h"
#include "game/oam_manager.h"
#include "game/sprite_cell.h"

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[0x584];
    int opponentWait;
} Ov020BoardMarkers;

extern Main_02096fa8 data_02096fa8;
extern OamManager gOv020_BoardOamManager;
extern int NNS_G2dEntryOamManagerOam(OamManager *manager, const Sprite *entries, int count);

void func_ov020_02267658(Ov020BoardMarkers *self) {
    Sprite sprite;
    int frame, x, tile;

    frame = self->opponentWait;
    if (frame <= 30) {
        return;
    }
    tile = (0x9f00 + ((frame / 32 % 4) << 10)) / 128;
    x = 224 - (data_02096fa8.unk4_3 ? 48 : 0);
    sprite.attr01 = ((x & 0x1ff) << 16) | 0x80002000;
    sprite.attr2 = tile | 0x3000;
    NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
}
