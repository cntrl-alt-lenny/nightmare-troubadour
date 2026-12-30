typedef unsigned short u16;
typedef unsigned int u32;

typedef struct CellAnimation CellAnimation;

typedef struct {
    void *unk0;
    int unk4;
} SpritePalette;

typedef struct {
    int unk0;
    int unk4;
    CellAnimation *unk8[24];
    void *loaded[2];
    void *coloursFile;
    SpritePalette *colours;
    int pictureOffset;
    int paletteOffset;
    char pad80[0x18];
    u32 person : 8;
    u32 expression : 4;
    u32 layer : 5;
    u32 priority : 2;
    u32 order : 5;
    u32 extendedPalette : 1;
    u32 talking : 1;
    u32 blinking : 1;
    u32 shown : 1;
    u32 animated : 1;
    u32 separateColours : 1;
    u32 unk98_30 : 2;
    u16 unk9c;
    u16 paletteSize;
} Portrait;

extern void func_ov000_021c1894(Portrait *portrait);
extern void func_0201c2f8(void);
extern int func_0201bd28(int layer);
extern void func_0201bb2c(int *arg0, int *arg1, void *arg2, int arg3, int arg4, int arg5, char **arg6, int arg7, int arg8, void **arg9);
extern void *func_0201be34(void *colours, const char *path);

void func_ov000_021c197c(Portrait *portrait, char **paths, int paletteSize) {
    char *files[4];
    int i;

    if (portrait->loaded[0] != 0) {
        func_ov000_021c1894(portrait);
    }
    for (i = 0; i < 4; i++) {
        files[i] = paths[i];
    }
    if (portrait->separateColours) {
        files[3] = 0;
    }
    portrait->paletteSize = paletteSize;
    func_0201c2f8();
    func_0201bb2c(&portrait->unk0, &portrait->unk4, portrait->unk8, portrait->pictureOffset,
        portrait->paletteOffset, func_0201bd28(portrait->layer), files, portrait->extendedPalette,
        paletteSize, portrait->loaded);
    if (portrait->separateColours) {
        portrait->coloursFile = func_0201be34(&portrait->colours, paths[3]);
        portrait->colours->unk4 = portrait->extendedPalette;
    }
}
