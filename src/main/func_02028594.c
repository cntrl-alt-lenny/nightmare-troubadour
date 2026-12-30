#include "game/memory_clear.h"

typedef unsigned short u16;

typedef struct {
    char pad0[0xc];
    u16 headerSize;
    u16 count;
} GraphicsFile;

typedef struct {
    GraphicsFile *file;
    int unk4;
    int map;
    int tileOffset;
    short paletteOffset;
    u16 spriteCount;
    u16 layer : 4;
    u16 unk14_4 : 12;
    u16 unk16;
    int unk18;
    int unk1c;
    int unk20;
} GraphicsLoadRequest;

typedef struct CardText {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    char pad24[0x34];
    int unk58;
    int unk5C;
    int unk60;
} CardText;

extern CardText gCardText;
extern const char *data_02063330[];
extern const char data_02069d1c[];
extern int OS_SPrintf(char *dst, const char *format, ...);
extern int func_0201bafc(void *dest);
extern void *func_02006d98(const char *name, int align);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);
extern void *Layer_GetTiles(int layer);

void func_02028594(int attribute) {
    char path[32];
    GraphicsLoadRequest load;

    if (gCardText.unk18 == attribute) {
        return;
    }
    gCardText.unk18 = attribute;
    if (attribute != 0) {
        OS_SPrintf(path, data_02069d1c, data_02063330[attribute - 1]);
        func_0201bafc(&load);
        load.file = func_02006d98(path, 4);
        load.layer = gCardText.unk60;
        load.map = -1;
        load.tileOffset = 0x18e0;
        load.paletteOffset = 0x160;
        GraphicsLoad_Run(&load);
        func_02006d70(load.file);
        return;
    }
    MI_CpuClearFast((char *)Layer_GetTiles(gCardText.unk60) + 0x18e0, 0x80);
}
