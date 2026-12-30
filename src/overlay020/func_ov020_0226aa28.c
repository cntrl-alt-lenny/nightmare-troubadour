#include "game/ov020_shared.h"

#define OBJ_PALETTE_ROW_1 ((void *)0x05000620)

typedef struct GraphicsLoadRequest {
    void *file;
    int unk4;
    int map;
    int tileOffset;
    short paletteOffset;
    unsigned short spriteCount;
    unsigned short layer : 4;
    unsigned short unk14_4 : 1;
    unsigned short unk14_5 : 11;
    unsigned short unk16;
    unsigned int unk18_0 : 14;
    unsigned int unk18_14 : 3;
    unsigned int unk18_17 : 15;
    int unk1c;
    int unk20;
} GraphicsLoadRequest;

extern const char data_ov020_0227f0a4[];
extern const char *data_ov020_0227da08[];
extern void *func_02006d98(const char *path, int mode);
extern int func_0201bafc(GraphicsLoadRequest *load);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);
extern void MIi_CpuCopyFast(const void *src, void *dst, u32 size);

void func_ov020_0226aa28(Ov020_022834ac *self) {
    int i;
    void *file;
    GraphicsLoadRequest cursor;
    GraphicsLoadRequest load;
    u32 j;

    self->unk68 = -1;
    for (i = 0; i < 5; i++) {
        self->unk4[i] = self->actions[i] = self->unk40[i] = -1;
    }
    file = func_02006d98(data_ov020_0227f0a4, 4);
    func_0201bafc(&cursor);
    cursor.file = file;
    cursor.layer = 9;
    cursor.tileOffset = 0x1400;
    cursor.paletteOffset = 0x20;
    GraphicsLoad_Run(&cursor);
    func_02006d70(file);
    MIi_CpuCopyFast(OBJ_PALETTE_ROW_1, self->unk74, 0x20);
    for (j = 0; j < 3; j++) {
        file = func_02006d98(data_ov020_0227da08[j], 4);
        func_0201bafc(&load);
        load.layer = 9;
        load.file = file;
        load.tileOffset = -1;
        load.unk14_4 = 1;
        load.paletteOffset = (j + 2) << 9;
        GraphicsLoad_Run(&load);
        func_02006d70(file);
    }
}
