#include "game/memory_clear.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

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

typedef struct CellAnimation CellAnimation;

typedef struct {
    u8 pad0[8];
    CellAnimation *unk8;
    u8 padC[0x54];
    u32 unk60_0 : 8;
    u32 unk60_8 : 3;
    u32 unk60_11 : 21;
    u8 pad64[4];
    u32 unk68_0 : 19;
    u32 unk68_19 : 8;
    u32 unk68_27 : 5;
    u8 unk6C;
    u8 pad6D[7];
} UnkStruct;

typedef struct {
    int unk0[4];
} Unk02269f7c;

extern UnkStruct data_ov015_0226b9c4;
extern int data_ov015_0226b9c8;
extern int data_ov015_0226b9cc;
extern int data_ov015_0226b9e0;
extern const Unk02269f7c data_ov015_02269f7c;
extern const char data_ov015_0226a098[];

extern void func_0201bb2c(int *arg0, int *arg1, void *arg2, int arg3, int arg4, int arg5, char *arg6, int arg7, int arg8, void *arg9);
extern int func_0201bafc(void *dest);
extern void *func_02006d98(const char *path, int mode);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void CellAnimation_SetFrame(CellAnimation *sprite, u16 frame);

void func_ov015_02266148(int value) {
    Unk02269f7c files;
    GraphicsLoadRequest load;

    MI_CpuClear32(&data_ov015_0226b9c4, sizeof(data_ov015_0226b9c4));
    files = data_ov015_02269f7c;
    func_0201bb2c((int *)&data_ov015_0226b9c4, &data_ov015_0226b9c8, &data_ov015_0226b9cc, 0x80, 0, 2, (char *)&files, 1, 0x200, &data_ov015_0226b9e0);
    func_0201bafc(&load);
    load.file = func_02006d98(data_ov015_0226a098, 4);
    load.layer = 9;
    load.paletteOffset = 0x20;
    load.unk14_4 = 0;
    GraphicsLoad_Run(&load);
    CellAnimation_SetFrame(data_ov015_0226b9c4.unk8, (value >> 8) / 64 * 5);
    data_ov015_0226b9c4.unk68_19 = 0x40;
    data_ov015_0226b9c4.unk60_8 = 7;
    data_ov015_0226b9c4.unk6C = 0xff;
}
