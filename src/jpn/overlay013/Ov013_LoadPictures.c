#include "../game/background_load.h"
#include "../game/save.h"

typedef struct {
    const char *upper;
    const char *lower;
} PicturePair;

typedef struct {
    PicturePair pairs[2][3];
} PictureTable;

extern const PictureTable data_ov013_02273744;
extern const char data_ov013_022736c0[];

extern int func_020580f4(const char *a, const char *b);
extern void *func_02006c8c(const char *path, int mode);
extern void func_02006c64(void *arg0);

void Ov013_LoadPictures(int pair) {
    PictureTable table = data_ov013_02273744;
    int row = gSave.language != 0;

    if (func_020580f4(table.pairs[row][pair].lower, data_ov013_022736c0) != 0) {
        GraphicsLoadRequest load;

        func_0201b900(&load);
        load.file = func_02006c8c(table.pairs[row][pair].lower, 4);
        load.layer = 0;
        load.x = 0;
        load.y = 0;
        load.map = 0;
        load.tileOffset = 0;
        load.useExtendedPalette = 0;
        load.paletteOffset = 0;
        GraphicsLoad_Run(&load);
        func_02006c64(load.file);
    }
    {
        GraphicsLoadRequest load;

        func_0201b900(&load);
        load.file = func_02006c8c(table.pairs[row][pair].upper, 4);
        load.layer = 5;
        load.x = 0;
        load.y = 0;
        load.map = 0;
        load.tileOffset = 0;
        load.useExtendedPalette = 0;
        load.paletteOffset = 0;
        GraphicsLoad_Run(&load);
        func_02006c64(load.file);
    }
}
