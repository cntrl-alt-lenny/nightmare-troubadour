#include "game/memory_clear.h"

typedef unsigned int u32;

typedef struct {
    char pad0[0xc];
    short unkc;
    char pade[0xa];
} UnkEntry_02019a88;

typedef struct {
    UnkEntry_02019a88 unk0[40];
    char pad3c0[0xbc];
    u32 unk47c_0 : 4;
    u32 unk47c_4 : 28;
    u32 unk480;
    char pad484[8];
    int unk48c;
    char pad490[4];
    u32 unk494;
    char pad498[4];
    int unk49c;
    int unk4a0;
    char pad4a4[0x10];
    u32 unk4b4;
    u32 unk4b8;
    int unk4bc;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);

void func_02019240(void) {
    UnkStruct_02019a88 *work = func_02019a88();
    u32 i;

    MI_CpuClear32(work, sizeof(*work));
    for (i = 0; i < 40; i++) {
        work->unk0[i].unkc = -1;
    }
    work->unk47c_0 = 1;
    work->unk4a0 = 0x100000;
    work->unk49c = work->unk4a0;
    work->unk4b4 = 0;
    work->unk4bc = 0;
    work->unk4b8 = 0;
    work->unk480 |= 0x1000000;
    work->unk494 |= 0x80;
}
