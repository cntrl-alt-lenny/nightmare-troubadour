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

extern const char data_ov020_0227cb78[];
extern const char data_ov020_0227cb90[];
extern void *func_02006cbc(const char *path, int mode);
extern void func_02006c94(void *arg0);

void func_ov020_02265984(Ov020BoardMarkers *self, int player, int area, int index, int fusion) {
    GraphicsLoadRequest load;
    Ov020Mark mark;
    void *file;
    int i;

    if (self->markCount == 0) {
        file = func_02006cbc(fusion ? data_ov020_0227cb78 : data_ov020_0227cb90, 4);
        func_0201b948(&load);
        load.layer = 9;
        load.file = file;
        load.tileOffset = 0x8200;
        load.useExtendedPalette = 1;
        load.paletteOffset = -1;
        GraphicsLoad_Run(&load);
        func_02006c94(file);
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
