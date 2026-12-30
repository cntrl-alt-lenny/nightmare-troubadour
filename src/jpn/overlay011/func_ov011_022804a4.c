#include <nitro/mi.h>
#include "../game/ov000_object.h"
#include "../game/ov000_core.h"
#include "../game/ov011_shared.h"
#include "../game/ov000_shared.h"


typedef struct {
    Ov000Object unk0;
    Ov000Texture *unkdc;
    u32 unke0_0 : 1;
    u32 unke0_1 : 31;
} Ov011_0227e0ac;

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position unk0[5];
} Positions;

typedef struct {
    u8 unk0, unk1;
} Frames;

extern Ov000Object data_ov011_02292740;
extern Ov011_0227e0ac data_ov011_02292d0c[5];
extern const Frames data_ov011_02280850[5];
extern const char data_ov011_02280f08[];
extern const char data_ov011_02280f24[];
extern const Positions data_ov011_02280ee0;

extern void func_ov000_021b916c(Ov000Object *obj, Ov000Texture *texture);
extern void func_ov000_021b9520(Ov000Object *self, u32 value);
extern int func_ov011_022806dc(Ov000Button *item);
extern void func_ov000_021b8de8(Ov000_021bafcc *arg0);
extern void func_ov000_021b8e60(Ov000_021bafcc *arg0, const char *arg1, const char *arg2);
extern void *func_ov011_0227b0f4(void);
extern void func_ov000_021b8fc8(Ov000_021bb0d0 *entry, Ov000Texture *texture, Ov000_021bafcc *obj, int index);
extern void func_ov000_021b94a8(Ov000Object *self, int x, int y);

int func_ov011_022804a4(void) {
    Ov011_0227da00 *work = &data_ov011_02292660;
    int k;
    Ov000_021bafcc *cells;
    Ov000_021bafcc *obj;
    Ov000Object *model;
    Ov000Button *item;
    u32 i;
    Ov011_0227e0ac *entry;
    int j;
    int y;

    MI_CpuClear32(work, sizeof(*work));
    func_ov000_021b916c(&work->unk0, 0);
    func_ov000_021b9520(&work->unk0, 1);
    /* Removing the pointer conversion eliminates a separate address load. */
    model = (void *)&data_ov011_02292740;
    func_ov000_021b916c(model, 0);
    func_ov000_021b9520(model, 1);
    entry = data_ov011_02292d0c;
    for (i = 0; i < 5; i++, entry++) {
        func_ov000_021b916c(&entry->unk0, 0);
        func_ov000_021b9520(&entry->unk0, 1);
    }
    model = &work->unkb20;
    func_ov000_021b916c(model, 0);
    func_ov000_021b9520(model, 1);

    cells = &work->unk1bc;
    item = work->unk648;
    for (k = 0, y = 0x18; k < sizeof(work->unk648) / sizeof(*item); item++, y += 0x1a, k++) {
        func_ov000_021b44d8(item, 0x2a, y, 0xc8, 0x1a);
        func_ov000_021b44c4(item, func_ov011_022806dc);
        func_ov000_021b44cc(item, data_ov011_02280850[k].unk0, data_ov011_02280850[k].unk1);
        item->id = k;
    }

    obj = &work->unk1bc;
    func_ov000_021b8de8(obj);
    func_ov000_021b8e60(obj, data_ov011_02280f08, data_ov011_02280f24);
    for (j = 0; j < 7; j++) {
        func_ov000_021b8e20(obj, j, 0);
    }
    {
        Positions positions = data_ov011_02280ee0;
        Ov000_021bb0d0 *owner = work->unk1d4;

        for (i = 0, y = 0x1d; i < 5; owner++, y += 0x1a, i++) {
            func_ov000_021b8fc8(owner, func_ov011_0227b0f4(), cells, data_ov011_02280850[i].unk0);
            func_ov000_021b94a8(&owner->unk4, (positions.unk0[i].x + 0x2d) << 12,
                                (y + positions.unk0[i].y) << 12);
            func_ov000_021b942c(&owner->unk4, 7);
        }
    }
    return 1;
}
