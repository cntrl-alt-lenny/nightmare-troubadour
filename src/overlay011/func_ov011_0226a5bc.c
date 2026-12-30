#include "game/memory_clear.h"
#include "game/ov000_object.h"

typedef struct {
    u8 pad0[0xd0];
    u32 unkD0 : 8;
    u32 unkD1 : 8;
    u32 unkD2_0 : 1;
    u32 unkD2_1 : 1;
    u32 unkD2_2 : 1;
    u32 unkD2_3 : 1;
    u8 padD4[8];
} UnkStruct;

typedef struct {
    UnkStruct unk0[4];
    u32 unk370_0 : 1;
    u32 unk370_1 : 4;
    u32 unk370_5 : 4;
    u32 unk370_9 : 8;
    u32 unk370_17 : 4;
    u32 unk370_21 : 4;
    int unk374;
    int unk378;
    int unk37c;
    int unk380;
} Work;

extern void func_ov000_021bb318(Ov000Object *self, Ov000Texture *texture);
extern void func_ov000_021bb5d8(Ov000Object *self, int value);
extern void func_ov000_021bb6cc(Ov000Object *self, u32 value);
extern void func_ov000_021bb68c(Ov000Object *self, u32 value);

void func_ov011_0226a5bc(Work *work) {
    UnkStruct *entry = work->unk0;
    u32 i;

    MI_CpuClear32(work, sizeof(Work));
    for (i = 0; i < 4; i++, entry++) {
        func_ov000_021bb318((Ov000Object *)entry, 0);
        func_ov000_021bb5d8((Ov000Object *)entry, 0);
        func_ov000_021bb6cc((Ov000Object *)entry, 1);
        func_ov000_021bb68c((Ov000Object *)entry, 0);
    }
    work->unk370_21 = 15;
    work->unk370_1 = 1;
    work->unk370_5 = 1;
}
