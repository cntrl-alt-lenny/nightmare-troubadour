#include "../game/background_load.h"
#include "../game/save.h"

typedef struct {
    const char *upper;
    const char *lower;
} PicturePair;

typedef struct {
    PicturePair pairs[2][3];
} PictureTable;

extern const PictureTable data_ov013_02275924;
extern const char data_ov013_022758a0[];

extern int func_02058134(const char *a, const char *b);
extern void *func_02006cbc(const char *path, int mode);
extern void func_02006c94(void *arg0);

void Ov013_LoadPictures(int pair) {
    PictureTable table = data_ov013_02275924;
    int row = gSave.language != 0;

    if (func_02058134(table.pairs[row][pair].lower, data_ov013_022758a0) != 0) {
        GraphicsLoadRequest load;

        func_0201b948(&load);
        load.file = func_02006cbc(table.pairs[row][pair].lower, 4);
        load.layer = 0;
        load.x = 0;
        load.y = 0;
        load.map = 0;
        load.tileOffset = 0;
        load.useExtendedPalette = 0;
        load.paletteOffset = 0;
        GraphicsLoad_Run(&load);
        func_02006c94(load.file);
    }
    {
        GraphicsLoadRequest load;

        func_0201b948(&load);
        load.file = func_02006cbc(table.pairs[row][pair].upper, 4);
        load.layer = 5;
        load.x = 0;
        load.y = 0;
        load.map = 0;
        load.tileOffset = 0;
        load.useExtendedPalette = 0;
        load.paletteOffset = 0;
        GraphicsLoad_Run(&load);
        func_02006c94(load.file);
    }
}
