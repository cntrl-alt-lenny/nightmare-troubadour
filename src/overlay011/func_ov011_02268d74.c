#include "game/memory_clear.h"
#include "game/ov000_object.h"

typedef struct {
    u32 active : 1;
    u32 shown : 1;
    u32 unk0_2 : 5;
    u32 x : 9;
    u32 y : 9;
    u8 width, height, animation, frame;
    u8 unk8;
    u8 pad9[0xb];
} Ov000Button;

typedef struct {
    Ov000Object unk0;
    u8 paddc[8];
} UnkE4;

typedef struct {
    Ov000Object unk0, unkdc;
    u8 pad1b8[8];
} Unk1c0;

typedef struct {
    Ov000Object unk0[4];
    u8 pad370[0x14];
} Work;

typedef struct {
    u8 unk0, unk1, unk2, unk3;
} UnkRect;

typedef struct {
    UnkRect unk0[6];
} UnkStruct_0226c0a4;

typedef struct {
    Ov000Object unk0;
    u8 paddc[0x6e0];
    Ov000Object unk7bc[4];
    Ov000Object unkb2c[6];
    Ov000Object unk1054[3];
    UnkE4 unk12e8[6];
    Unk1c0 unk1840[1];
    u8 pad1a00[4];
    Work unk1a04;
    Ov000Object unk1d88[6];
    int *unk22b0;
    Ov000Button unk22b4[6];
    u8 pad232c[4];
    u32 unk2330_0 : 9;
    u32 unk2330_9 : 4;
    u32 unk2334;
} UnkStruct_0227b6c8;

extern UnkStruct_0227b6c8 data_ov011_0227b6c8;
extern Ov000Object data_ov011_0227b7a4[8];
extern UnkStruct_0226c0a4 data_ov011_0226c0a4;
extern void func_ov000_021bb318(Ov000Object *obj, Ov000Texture *texture);
extern void func_ov000_021bb6cc(Ov000Object *self, u32 value);
extern void func_ov000_021b6678(Ov000Button *button, u32 x, u32 y, int width, int height);
extern void func_ov000_021bb1e4(Ov000Object *obj, void (*callback)(Ov000Object *));
extern void func_ov011_0226a7d4(Ov000Object *self);
extern void func_ov011_0226a5bc(Work *work);

void func_ov011_02268d74(void) {
    UnkStruct_0227b6c8 *work = &data_ov011_0227b6c8;
    Ov000Object *obj;
    u32 i;
    u32 j;
    UnkE4 *entry;
    int k;
    Ov000Object *second;
    Unk1c0 *pair;

    MI_CpuClear32(work, sizeof(*work));
    func_ov000_021bb318(&work->unk0, 0);
    func_ov000_021bb6cc(&work->unk0, 1);
    obj = data_ov011_0227b7a4;
    for (i = 0; i < 8; i++, obj++) {
        func_ov000_021bb318(obj, 0);
        func_ov000_021bb1e4(obj, func_ov011_0226a7d4);
        obj->unkCC = (u16)(((u8)(i + 1) << 8) | 1);
    }
    obj = work->unk7bc;
    for (i = 0; i < 4; i++, obj++) {
        func_ov000_021bb318(obj, 0);
        func_ov000_021bb1e4(obj, func_ov011_0226a7d4);
        obj->unkCC = (u16)(((u8)(i + 1) << 8) | 2);
    }
    obj = work->unkb2c;
    for (i = 0; i < 6; i++, obj++) {
        func_ov000_021bb318(obj, 0);
        func_ov000_021bb1e4(obj, func_ov011_0226a7d4);
        obj->unkCC = (u16)(((u8)(i + 1) << 8) | 3);
    }
    obj = work->unk1054;
    for (i = 0; i < 3; i++, obj++) {
        func_ov000_021bb318(obj, 0);
        func_ov000_021bb1e4(obj, func_ov011_0226a7d4);
        obj->unkCC = (u16)(((u8)(i + 1) << 8) | 4);
    }
    entry = work->unk12e8;
    for (j = 0; j < 6; j++, entry++) {
        func_ov000_021bb318(&entry->unk0, 0);
        func_ov000_021bb6cc(&entry->unk0, 1);
    }
    func_ov011_0226a5bc(&work->unk1a04);
    obj = work->unk1d88;
    for (i = 0; i < 6; i++, obj++) {
        func_ov000_021bb318(obj, 0);
    }
    pair = work->unk1840;
    for (k = 0; k < sizeof(work->unk1840) / sizeof(*pair); k++, pair++) {
        second = &pair->unkdc;
        func_ov000_021bb318(&pair->unk0, 0);
        func_ov000_021bb318(second, 0);
        func_ov000_021bb6cc(&pair->unk0, 1);
        func_ov000_021bb6cc(second, 1);
    }
    for (i = 0; i < 6; i++) {
        UnkStruct_0226c0a4 rects = data_ov011_0226c0a4;
        func_ov000_021b6678(&work->unk22b4[i], rects.unk0[i].unk0, rects.unk0[i].unk1, rects.unk0[i].unk2, rects.unk0[i].unk3);
    }
    work->unk2330_9 = 1;
}
