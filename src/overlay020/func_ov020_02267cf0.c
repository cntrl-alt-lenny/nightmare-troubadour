#include "game/background_load.h"

typedef unsigned short u16;

typedef struct {
    u16 player : 1;
    u16 area : 5;
    u16 index : 8;
    u16 faceUp : 1;
    u16 battlePosition : 1;
} Ov020BoardLocation;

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

extern const char data_ov020_0227ef28[];
extern const char data_ov020_0227ef40[];
extern void *func_02006d98(const char *path, int mode);
extern void func_02006d70(void *arg0);

void func_ov020_02267cf0(Ov020BoardMarkers *self, int player, int area, int index, int fusion) {
    GraphicsLoadRequest load;
    Ov020Mark mark;
    void *file;
    int i;

    if (self->markCount == 0) {
        file = func_02006d98(fusion ? data_ov020_0227ef28 : data_ov020_0227ef40, 4);
        func_0201bafc(&load);
        load.layer = 9;
        load.file = file;
        load.tileOffset = 0x8200;
        load.useExtendedPalette = 1;
        load.paletteOffset = -1;
        GraphicsLoad_Run(&load);
        func_02006d70(file);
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
