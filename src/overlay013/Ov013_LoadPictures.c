typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    void *file;
    char pad4[4];
    int map;
    int tileOffset;
    short paletteOffset;
    char pad12[2];
    u16 layer : 4;
    u16 useExtendedPalette : 1;
    u16 unk14_5 : 11;
    char pad16[2];
    u32 x : 7;
    u32 y : 7;
    u32 unk18_14 : 18;
    char pad1c[8];
} GraphicsLoadRequest;

typedef struct {
    int unk0;
    u32 version : 3;
    u32 unk4_3 : 29;
} Struct_02096fa8;

typedef struct {
    const char *upper;
    const char *lower;
} PicturePair;

typedef struct {
    PicturePair pairs[2][3];
} PictureTable;

extern const PictureTable data_ov013_0225e904;
extern Struct_02096fa8 data_02096fa8;
extern const char data_ov013_0225e880[];

extern int func_02058e20(const char *a, const char *b);
extern int func_0201bafc(void *dest);
extern void *func_02006d98(const char *path, int mode);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);

void Ov013_LoadPictures(int pair) {
    PictureTable table = data_ov013_0225e904;
    int row = data_02096fa8.version != 0;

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
