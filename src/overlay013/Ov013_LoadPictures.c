#include "game/background_load.h"
#include "game/save.h"

typedef struct {
    const char *upper;
    const char *lower;
} PicturePair;

typedef struct {
    PicturePair pairs[2][3];
} PictureTable;

extern const PictureTable data_ov013_0225e904;
extern const char data_ov013_0225e880[];

extern int func_02058e20(const char *a, const char *b);
extern void *func_02006d98(const char *path, int mode);
extern void func_02006d70(void *arg0);

void Ov013_LoadPictures(int pair) {
    PictureTable table = data_ov013_0225e904;
    int row = gSave.language != 0;

    if (func_02058e20(table.pairs[row][pair].lower, data_ov013_0225e880) != 0) {
        GraphicsLoadRequest load;

        func_0201bafc(&load);
        load.file = func_02006d98(table.pairs[row][pair].lower, 4);
        load.layer = 0;
        load.x = 0;
        load.y = 0;
        load.map = 0;
        load.tileOffset = 0;
        load.useExtendedPalette = 0;
        load.paletteOffset = 0;
        GraphicsLoad_Run(&load);
        func_02006d70(load.file);
    }
    {
        GraphicsLoadRequest load;

        func_0201bafc(&load);
        load.file = func_02006d98(table.pairs[row][pair].upper, 4);
        load.layer = 5;
        load.x = 0;
        load.y = 0;
        load.map = 0;
        load.tileOffset = 0;
        load.useExtendedPalette = 0;
        load.paletteOffset = 0;
        GraphicsLoad_Run(&load);
        func_02006d70(load.file);
    }
}
