#include "game/memory_clear.h"

typedef struct {
    char pad0[0xc];
    unsigned short headerSize, count;
} GraphicsFile;

typedef struct {
    GraphicsFile *file;
    int unk4;
    int map;
    int tileOffset;
    short paletteOffset;
    unsigned short spriteCount;
    unsigned short layer : 4;
    unsigned short unk14_4 : 12;
    unsigned short unk16;
    int unk18, unk1c, unk20;
} GraphicsLoadRequest;

typedef struct {
    char pad0[0x80];
    int unk80, unk84, unk88, unk8c;
    char pad90[4];
    int unk94, unk98;
} UnkStruct;

extern const char *data_ov003_021b9800[];
extern const char data_ov003_021b9a84[];
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006d98(const char *name, int align);
extern void func_02006d70(void *arg0);
extern int func_0201bafc(void *dest);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern int G2_GetBG3CharPtr(void);

int func_ov003_021b7084(UnkStruct *self, int index) {
    if (self->unk98 != index + 0x16) {
        self->unk98 = index + 0x16;
        if (index != 0) {
            char path[32];
            GraphicsLoadRequest load;
            GraphicsFile *file;

            OS_SPrintf(path, data_ov003_021b9a84, data_ov003_021b9800[index - 1]);
            file = func_02006d98(path, 4);
            func_0201bafc(&load);
            load.file = file;
            load.layer = 3;
            load.map = -1;
            load.tileOffset = 0x1960;
            load.paletteOffset = 0x80;
            GraphicsLoad_Run(&load);
            func_02006d70(file);
        } else {
            MI_CpuClearFast((char *)G2_GetBG3CharPtr() + 0x1960, 0x80);
        }
    }
    return 1;
}
