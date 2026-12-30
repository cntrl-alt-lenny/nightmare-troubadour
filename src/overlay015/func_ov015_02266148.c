#include "game/background_load.h"
#include "game/memory_clear.h"
#include "game/ov015_shared.h"

typedef struct {
    int unk0[4];
} Unk02269f7c;

extern int data_ov015_0226b9c8;
extern int data_ov015_0226b9cc;
extern int data_ov015_0226b9e0;
extern const Unk02269f7c data_ov015_02269f7c;
extern const char data_ov015_0226a098[];

extern void func_0201bb2c(int *arg0, int *arg1, void *arg2, int arg3, int arg4, int arg5, char *arg6, int arg7, int arg8, void *arg9);
extern void *func_02006d98(const char *path, int mode);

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
    load.useExtendedPalette = 0;
    GraphicsLoad_Run(&load);
    CellAnimation_SetFrame(data_ov015_0226b9c4.unk8, (value >> 8) / 64 * 5);
    data_ov015_0226b9c4.unk68_19 = 0x40;
    data_ov015_0226b9c4.unk60_8 = 7;
    data_ov015_0226b9c4.unk6C = 0xff;
}
