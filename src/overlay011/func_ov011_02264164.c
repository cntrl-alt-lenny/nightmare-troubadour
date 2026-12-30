#include "game/ov000_object.h"
#include "game/ov000_core.h"
#include "game/memory_clear.h"
#include "game/main_shared.h"

typedef struct Model Model;
typedef Ov000Button UnkParam;
typedef Ov000Object Object;

typedef struct Ov011_0227906c {
    u8 pad0[0x18];
    u32 : 9;
    u32 unk18_9 : 4;
    u8 pad1c[0x9bc];
    int unk9d8;
    int unk9dc;
    int unk9e0;
    u8 pad9e4[8];
    u32 : 20;
    u32 unk9ec_20 : 4;
} Ov011_0227906c;

typedef struct Ov011_0227996c {
    u8 pad0[0xf4];
    u16 unkf4;
} Ov011_0227996c;

typedef struct Ov011Row {
    Ov000Object unk0[25];
    Ov000Texture *unk157c;
    void *unk1580;
    u16 unk1584;
    u16 unk1586;
    u8 unk1588;
    u8 unk1589;
    u8 pad158a[2];
} Ov011Row;

typedef struct Ov011_02262328 {
    Ov000Object unk0;
    Ov000Object unkdc;
    Ov000Object unk1b8;
    Ov000Texture *unk294;
    u8 pad298[8];
} Ov011_02262328;

typedef struct Ov011_0227269c {
    Ov011_02262328 unk0[40];
    Ov000Object unk6900;
    u8 pad69dc[0x10];
} Ov011_0227269c;

typedef struct Ov011_0226d06c {
    Ov011Row unk0[4];
    Ov011_0227269c unk5630;
    Ov000Object unkc01c[3];
    u8 padc2b0[0x1c];
    Ov000Button unkc2cc[2];
    Ov000Object unkc2f4[3];
    u32 unkc588_0 : 2;
    Ov000Object unkc58c[4];
    Ov000Object unkc8fc;
    int unkc9d8;
    int unkc9dc;
    int unkc9e0;
    u8 padc9e4[8];
    u32 : 16;
    u32 unkc9ec_16 : 4;
    u32 unkc9f0;
    u32 : 16;
    u32 unkc9f4_16 : 3;
    u32 unkc9f4_19 : 3;
    int unkc9f8[5];
} Ov011_0226d06c;

extern Ov011_0227906c data_ov011_0227906c;
extern Ov011_0227996c data_ov011_0227996c;
extern Ov011_0226d06c data_ov011_0226d06c;
extern Main_02096fa8 gSave;
extern int data_ov011_0226c2e4[];

extern void *func_ov000_021bdbbc(void);
extern void func_ov000_021bb318(Ov000Object *obj, Ov000Texture *texture);
extern void func_ov000_021bb6cc(Ov000Object *self, u32 value);
extern void func_ov000_021bb6b4(Ov000Object *obj, int value);
extern void func_ov000_021bb5d8(Ov000Object *obj, int z);
extern void func_ov011_0226472c(int index, int value);
extern void func_ov000_021b6678(Ov000Button *button, u32 x, u32 y, int width, int height);
extern void func_ov000_021b6664(Ov000Button *button, int (*draw)(Ov000Button *button));
extern void func_ov000_021b666c(Ov000Button *button, int animation, int frame);
extern int func_ov011_0225f2c4(Ov000Object *model, int arg1, int index, int arg3);
extern void func_ov000_021bb654(Ov000Object *self, int x, int y);
extern void func_ov000_021bb1e4(Ov000Object *obj, void (*callback)(Ov000Object *));
extern void func_0203abf4(Model *model, int value);
extern void func_0203aad4(Model *model, int value);
extern int func_ov011_02264878(UnkParam *param);
extern void func_ov011_02264924(Object *obj);

void func_ov011_02264164(void)
{
    Ov011_0226d06c *work = &data_ov011_0226d06c;
    Ov011_0227906c *state = &data_ov011_0227906c;
    Ov011Row *row = work->unk0;
    Ov000Button *buttons;
    Ov011_0227269c *list;
    u32 i;
    int j;
    Ov011_02262328 *entry;
    Ov000Object *obj;

    MI_CpuClear32(&data_ov011_0226d06c, sizeof(data_ov011_0226d06c));
    data_ov011_0227996c.unkf4 = 0xffff;
    state->unk9d8 = 46;
    state->unk9dc = 16;
    state->unk9e0 = 108;
    state->unk9ec_20 = 15;
    state->unk18_9 = 15;
    work->unkc9ec_16 = gSave.unk4_4 ? 2 : 0;
    switch (data_ov011_0226c2e4[0x350]) {
    case 0:
        work->unkc9f4_16 = 2;
        work->unkc9f8[0] = work->unkc9f8[1] = work->unkc9f8[2] = 1;
        work->unkc9f8[3] = work->unkc9f8[4] = 0;
        break;
    case 1:
        work->unkc9f4_16 = 2;
        work->unkc9f8[1] = work->unkc9f8[2] = 1;
        work->unkc9f8[0] = work->unkc9f8[3] = work->unkc9f8[4] = 0;
        break;
    case 2:
        work->unkc9f4_16 = 1;
        work->unkc9f8[0] = work->unkc9f8[4] = 1;
        work->unkc9f8[1] = work->unkc9f8[2] = work->unkc9f8[3] = 0;
        break;
    }
    work->unkc9f4_19 = work->unkc9f4_16;
    for (i = 0; i < 4; i++, row++) {
        row->unk1589 = i * 36;
        obj = row->unk0;
        for (j = 0; j < 25; obj++, j++) {
            if (j == 0) {
                func_ov000_021bb318(obj, func_ov000_021bdbbc());
                func_ov000_021bb6cc(obj, 1);
            } else {
                func_ov000_021bb318(obj, 0);
                func_ov000_021bb6cc(obj, 1);
            }
            func_ov000_021bb6b4(obj, 0);
            func_ov000_021bb5d8(obj, work->unkc9e0);
        }
    }
    obj = work->unkc01c;
    func_ov000_021bb318(&obj[1], 0);
    func_ov000_021bb318(&obj[0], 0);
    func_ov000_021bb318(&obj[2], 0);
    func_ov000_021bb6cc(&obj[1], 1);
    func_ov000_021bb6cc(&obj[0], 1);
    func_ov000_021bb6cc(&obj[2], 1);

    buttons = work->unkc2cc;
    func_ov011_0226472c(work->unkc9f4_16, 1);
    work->unkc588_0 = 3;
    func_ov000_021b6678(&buttons[0], 240, 16, 16, 16);
    func_ov000_021b6664(&buttons[0], func_ov011_02264878);
    func_ov000_021b666c(&buttons[0], 0, 0);
    func_ov000_021b6678(&buttons[1], 240, 147, 16, 16);
    func_ov000_021b6664(&buttons[1], func_ov011_02264878);
    func_ov000_021b666c(&buttons[1], 1, 0);

    for (i = 0; i < 3; i++) {
        obj = &work->unkc2f4[i];
        func_ov000_021bb318(obj, 0);
        func_ov011_0225f2c4(obj, 0, i + 13, 0);
        func_ov000_021bb654(obj, 240 << 12, 16 << 12);
        func_ov000_021bb5d8(obj, work->unkc9e0);
        func_ov000_021bb6b4(obj, 1);
    }
    for (i = 0; i < 4; i++) {
        obj = &work->unkc58c[i];
        func_ov000_021bb318(obj, 0);
        func_ov011_0225f2c4(obj, 0, 26, 0);
        func_ov000_021bb5d8(obj, 9);
        func_ov000_021bb6b4(obj, 1);
    }

    for (i = 0; i < 40; i++) {
        Ov000Object *second;
        Ov000Object *third;

        entry = &work->unk5630.unk0[i];
        func_ov000_021bb318(&entry->unk0, func_ov000_021bdbbc());
        func_ov000_021bb6b4(&entry->unk0, 0);
        func_ov000_021bb5d8(&entry->unk0, work->unkc9e0);
        func_ov000_021bb1e4(&entry->unk0, func_ov011_02264924);
        second = &entry->unkdc;
        func_ov000_021bb318(second, 0);
        func_ov000_021bb6b4(second, 0);
        func_ov000_021bb5d8(second, 104);
        func_ov000_021bb6cc(second, 1);
        third = &entry->unk1b8;
        func_ov000_021bb318(third, 0);
        func_ov000_021bb6b4(third, 0);
        func_ov000_021bb5d8(third, 104);
        func_ov000_021bb6cc(third, 1);
    }
    list = &work->unk5630;
    func_ov000_021bb318(&list->unk6900, 0);
    func_ov000_021bb6cc(&list->unk6900, 1);

    obj = &work->unkc8fc;
    func_ov000_021bb318(obj, func_ov000_021bdbbc());
    func_0203abf4(obj->unk54, 0x7fff);
    func_0203aad4(obj->unk54, 24);
    func_ov000_021bb6b4(obj, 0);
}
