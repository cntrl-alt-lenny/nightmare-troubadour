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

typedef Ov000Button Ov000Item;

typedef struct {
    void *unk0;
    void *unk4;
    void **unk8;
    int unkC, unk10;
    u8 pad14[4];
} Object;

typedef Object Unk;
typedef Object Unk021bb00c;

typedef struct {
    int unk0;
    Ov000Object unk4;
    int unke0;
} Entry;

typedef struct {
    Ov000Object unk0;
    Ov000Texture *unkdc;
    u32 unke0_0 : 1;
    u32 unke0_1 : 31;
} Ov011_0227e0ac;

typedef struct {
    Ov000Object unk0;
    u8 paddc[0xe0];
    Object unk1bc;
    Entry unk1d4[5];
    Ov000Button unk648[5];
    Ov011_0227e0ac unk6ac[5];
    Ov000Object unkb20;
    u8 padbfc[8];
} Ov011_0227da00;

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position unk0[5];
} Positions;

typedef struct {
    u8 unk0, unk1;
} Frames;

extern Ov011_0227da00 data_ov011_0227da00;
extern Ov000Object data_ov011_0227dae0;
extern Ov011_0227e0ac data_ov011_0227e0ac[5];
extern const Frames data_ov011_0226bbe8[5];
extern const char data_ov011_0226c29c[];
extern const char data_ov011_0226c2b8[];
extern const Positions data_ov011_0226c274;

extern void func_ov000_021bb318(Ov000Object *obj, Ov000Texture *texture);
extern void func_ov000_021bb6cc(Ov000Object *self, u32 value);
extern void func_ov000_021b6678(Ov000Button *button, u32 x, u32 y, int width, int height);
extern void func_ov000_021b6664(Ov000Button *button, int (*draw)(Ov000Button *button));
extern void func_ov000_021b666c(Ov000Button *button, int animation, int frame);
extern int func_ov011_0226ba68(Ov000Item *item);
extern void func_ov000_021baf94(Unk *arg0);
extern void func_ov000_021bb00c(Unk021bb00c *arg0, const char *arg1, const char *arg2);
extern void func_ov000_021bafcc(Object *obj, int index, int active);
extern void *func_ov011_022662e4(void);
extern void func_ov000_021bb174(Entry *entry, Ov000Texture *texture, Object *obj, int index);
extern void func_ov000_021bb654(Ov000Object *self, int x, int y);
extern void func_ov000_021bb5d8(Ov000Object *obj, int z);

int func_ov011_0226b830(void) {
    Ov011_0227da00 *work = &data_ov011_0227da00;
    int k;
    Object *cells;
    Object *obj;
    Ov000Object *model;
    Ov000Button *item;
    u32 i;
    Ov011_0227e0ac *entry;
    int j;
    int y;

    MI_CpuClear32(work, sizeof(*work));
    func_ov000_021bb318(&work->unk0, 0);
    func_ov000_021bb6cc(&work->unk0, 1);
    model = (void *)&data_ov011_0227dae0;
    func_ov000_021bb318(model, 0);
    func_ov000_021bb6cc(model, 1);
    entry = data_ov011_0227e0ac;
    for (i = 0; i < 5; i++, entry++) {
        func_ov000_021bb318(&entry->unk0, 0);
        func_ov000_021bb6cc(&entry->unk0, 1);
    }
    model = &work->unkb20;
    func_ov000_021bb318(model, 0);
    func_ov000_021bb6cc(model, 1);

    cells = &work->unk1bc;
    item = work->unk648;
    for (k = 0, y = 0x18; k < sizeof(work->unk648) / sizeof(*item); item++, y += 0x1a, k++) {
        func_ov000_021b6678(item, 0x2a, y, 0xc8, 0x1a);
        func_ov000_021b6664(item, func_ov011_0226ba68);
        func_ov000_021b666c(item, data_ov011_0226bbe8[k].unk0, data_ov011_0226bbe8[k].unk1);
        item->unk8 = k;
    }

    obj = &work->unk1bc;
    func_ov000_021baf94(obj);
    func_ov000_021bb00c(obj, data_ov011_0226c29c, data_ov011_0226c2b8);
    for (j = 0; j < 7; j++) {
        func_ov000_021bafcc(obj, j, 0);
    }
    {
        Positions positions = data_ov011_0226c274;
        Entry *owner = work->unk1d4;

        for (i = 0, y = 0x1d; i < 5; owner++, y += 0x1a, i++) {
            func_ov000_021bb174(owner, func_ov011_022662e4(), cells, data_ov011_0226bbe8[i].unk0);
            func_ov000_021bb654(&owner->unk4, (positions.unk0[i].x + 0x2d) << 12,
                                (y + positions.unk0[i].y) << 12);
            func_ov000_021bb5d8(&owner->unk4, 7);
        }
    }
    return 1;
}
