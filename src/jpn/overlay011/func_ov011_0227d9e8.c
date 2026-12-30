#include <nitro/mi.h>
#include "../game/ov000_object.h"
#include "../game/ov000_core.h"
#include "../game/ov011_shared.h"

typedef struct {
    u8 unk0, unk1, unk2, unk3;
} UnkRect;

typedef struct {
    UnkRect unk0[6];
} UnkStruct_0226c0a4;

extern Ov000Object data_ov011_02290404[8];
extern UnkStruct_0226c0a4 data_ov011_02280d10;
extern void func_ov000_021b916c(Ov000Object *obj, Ov000Texture *texture);
extern void func_ov000_021b9520(Ov000Object *self, u32 value);
extern void func_ov000_021b9038(Ov000Object *obj, void (*callback)(Ov000Object *));
extern void func_ov011_0227f448(Ov000Object *self);
extern void func_ov011_0227f230(Ov011_0226a278 *work);

void func_ov011_0227d9e8(void) {
    Ov011_0227b6c8 *work = &data_ov011_02290328;
    Ov000Object *obj;
    u32 i;
    u32 j;
    Ov011_0227b6c8Part12E8 *entry;
    int k;
    Ov000Object *second;
    Ov011_0227b6c8Part1840 *pair;

    MI_CpuClear32(work, sizeof(*work));
    func_ov000_021b916c(&work->unk0, 0);
    func_ov000_021b9520(&work->unk0, 1);
    obj = data_ov011_02290404;
    for (i = 0; i < 8; i++, obj++) {
        func_ov000_021b916c(obj, 0);
        func_ov000_021b9038(obj, func_ov011_0227f448);
        obj->unkCC = (u16)(((u8)(i + 1) << 8) | 1);
    }
    obj = work->unk7bc;
    for (i = 0; i < 4; i++, obj++) {
        func_ov000_021b916c(obj, 0);
        func_ov000_021b9038(obj, func_ov011_0227f448);
        obj->unkCC = (u16)(((u8)(i + 1) << 8) | 2);
    }
    obj = work->unkb2c;
    for (i = 0; i < 6; i++, obj++) {
        func_ov000_021b916c(obj, 0);
        func_ov000_021b9038(obj, func_ov011_0227f448);
        obj->unkCC = (u16)(((u8)(i + 1) << 8) | 3);
    }
    obj = work->unk1054;
    for (i = 0; i < 3; i++, obj++) {
        func_ov000_021b916c(obj, 0);
        func_ov000_021b9038(obj, func_ov011_0227f448);
        obj->unkCC = (u16)(((u8)(i + 1) << 8) | 4);
    }
    entry = work->unk12e8;
    for (j = 0; j < 6; j++, entry++) {
        func_ov000_021b916c(&entry->unk0, 0);
        func_ov000_021b9520(&entry->unk0, 1);
    }
    func_ov011_0227f230(&work->unk1a04);
    obj = work->unk1d88;
    for (i = 0; i < 6; i++, obj++) {
        func_ov000_021b916c(obj, 0);
    }
    pair = work->unk1840;
    for (k = 0; k < sizeof(work->unk1840) / sizeof(*pair); k++, pair++) {
        second = &pair->unkdc;
        func_ov000_021b916c(&pair->unk0, 0);
        func_ov000_021b916c(second, 0);
        func_ov000_021b9520(&pair->unk0, 1);
        func_ov000_021b9520(second, 1);
    }
    for (i = 0; i < 6; i++) {
        UnkStruct_0226c0a4 rects = data_ov011_02280d10;
        func_ov000_021b44d8(&work->unk22b4[i], rects.unk0[i].unk0, rects.unk0[i].unk1, rects.unk0[i].unk2, rects.unk0[i].unk3);
    }
    work->unk2330_9 = 1;
}
