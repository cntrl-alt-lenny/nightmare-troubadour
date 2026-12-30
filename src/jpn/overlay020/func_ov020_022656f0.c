#include "../game/ov020_board.h"
#include "../game/background_load.h"

typedef unsigned short u16;

typedef union {
    u16 raw;
    Ov020BoardLocation location;
} Ov020Mark;

typedef struct {
    char pad0[0x596];
    Ov020Mark marks[5];
    int markCount;
    int markFade;
} Ov020BoardMarkers;

extern const char data_ov020_0227c8d8[];
extern const char data_ov020_0227c8f0[];
extern void *func_02006c8c(const char *path, int mode);
extern void func_02006c64(void *arg0);

void func_ov020_022656f0(Ov020BoardMarkers *self, int player, int area, int index, int fusion) {
    GraphicsLoadRequest load;
    Ov020Mark mark;
    void *file;
    int i;

    if (self->markCount == 0) {
        file = func_02006c8c(fusion ? data_ov020_0227c8d8 : data_ov020_0227c8f0, 4);
        func_0201b900(&load);
        load.layer = 9;
        load.file = file;
        load.tileOffset = 0x8200;
        load.useExtendedPalette = 1;
        load.paletteOffset = -1;
        GraphicsLoad_Run(&load);
        func_02006c64(file);
    }
    for (i = 0; i < self->markCount; i++) {
        if (self->marks[i].location.player == player && self->marks[i].location.area == area &&
                self->marks[i].location.index == index) {
            return;
        }
    }
    mark.location.player = player;
    mark.location.area = area;
    mark.location.index = index;
    mark.location.faceUp = 0;
    mark.location.battlePosition = fusion;
    self->marks[self->markCount++].raw = mark.raw;
}
