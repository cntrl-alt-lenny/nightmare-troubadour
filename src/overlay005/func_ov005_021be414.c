#include "game/memory_clear.h"

typedef struct GraphicsLoadRequest {
    void *file;
    int unk4;
    int map;
    int tileOffset;
    short paletteOffset;
    unsigned short spriteCount;
    unsigned short layer : 4;
    unsigned short unk14_4 : 12;
    unsigned short unk16;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
} GraphicsLoadRequest;

typedef struct {
    char pad0[0xb0];
    int unkb0;
    char padb4[4];
    int unkb8;
    int unkbc;
} Unk021be4f8;

extern const char *data_ov005_021c016c[];
extern char data_ov005_021c07a8[];
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006d98(const char *name, int align);
extern int func_0201bafc(void *dest);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);
extern void *G2S_GetBG3CharPtr(void);

int func_ov005_021be414(Unk021be4f8 *self, int type) {
    char path[32];
    GraphicsLoadRequest load;

    self->unkbc = type + 0x16;
    if (type != 0) {
        void *file;

        OS_SPrintf(path, data_ov005_021c07a8, data_ov005_021c016c[type - 1]);
        file = func_02006d98(path, 4);
        func_0201bafc(&load);
        load.file = file;
        load.layer = 8;
        load.map = -1;
        load.tileOffset = (self->unkb0 * 4 + 0x1d5) * 32;
        load.paletteOffset = (self->unkb0 + 7) * 32;
        GraphicsLoad_Run(&load);
        func_02006d70(file);
    } else {
        char *dst = (char *)G2S_GetBG3CharPtr() + (self->unkb0 * 4 + 0x1d5) * 32;

        MI_CpuClearFast(dst, 0x80);
    }
    return 1;
}
