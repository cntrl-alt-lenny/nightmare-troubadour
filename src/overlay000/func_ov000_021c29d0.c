typedef unsigned short u16;
typedef unsigned int u32;

typedef struct CellAnimation CellAnimation;
typedef struct SpritePalette SpritePalette;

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

extern Portrait data_ov000_0225d094[];

extern void func_ov000_021c1894(Portrait *portrait);
extern void func_ov000_021c1af0(Portrait *portrait);
extern void Ov000_SetPortraitPosition(Portrait *portrait, int x, int y);

int func_ov000_021c29d0(void) {
    Portrait *portrait = data_ov000_0225d094;
    int i;

    for (i = 0; i < 2; i++) {
        if (portrait[i].coloursFile != 0) {
            return 0;
        }
    }
    for (i = 0; i < 2; portrait++, i++) {
        if (portrait->loaded[0] != 0) {
            func_ov000_021c1894(portrait);
        }
        func_ov000_021c1af0(portrait);
        portrait->pictureOffset = 0x1880 + i * 0xf000;
        portrait->paletteOffset = (i + 4) << 9;
        portrait->extendedPalette = 1;
        portrait->layer = 9;
        portrait->priority = 2;
        Ov000_SetPortraitPosition(portrait, (i ? -256 : 256) << 12, 0);
        portrait->separateColours = 1;
    }
    return 1;
}
