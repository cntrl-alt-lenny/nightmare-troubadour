#include "../game/ov011_work.h"
#include "../game/ov000_object.h"
#include "../game/ov000_core.h"
#include "../game/ov000_shared.h"
#include "../game/ov011_shared.h"

typedef struct AnimationBank AnimationBank;
typedef struct CellAnimation CellAnimation;

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position unk0[2];
} Positions;

typedef struct {
    u16 x;
    u16 y;
} Point;

typedef struct {
    u8 unk0;
    u8 unk1;
} Frames;

extern const Positions data_ov011_02282da4;
extern const Positions data_ov011_02282d94;
extern const Positions data_ov011_02282d84;
extern Ov000Object data_ov011_02291938[2];
extern const Point data_ov011_02282a04[4];
extern const Point data_ov011_022829e4[4];
extern const Point data_ov011_022829f4[4];
extern const Frames data_ov011_022829dc[4];
extern const char data_ov011_02282db4[];
extern const char data_ov011_02282dd0[];
extern const char data_ov011_02282dec[];

extern Ov000Texture *func_ov011_02276658(void);
extern void func_ov000_021b926c(Ov000Object *obj, Ov000Texture *texture);
extern void func_ov000_021b957c(Ov000Object *model, int x, int y, int width, int height);
extern void func_ov000_021b9514(Ov000Object *obj, int x, int y);
extern void func_ov000_021b95a8(Ov000Object *self, int x, int y);
extern void func_ov000_021b9620(Ov000Object *self, u32 value);
extern int func_ov011_022762e4(Ov000Object *model, int arg1, int index, int arg3);
extern void func_ov000_021b8ee8(Ov000_021bafcc *obj);
extern void func_ov000_021b8f60(Ov000_021bafcc *obj, const char *arg1, const char *arg2);
extern void *func_02006cbc(const char *path, int mode);
extern int func_ov000_021b7108(Ov000Texture *texture);
extern void func_ov000_021b90c8(Ov000_021bb0d0 *entry, Ov000Texture *texture, Ov000_021bafcc *obj, int index);
extern int func_ov011_0227d140(Ov000Button *work);

void func_ov011_0227cce8(void) {
    Positions sizes = data_ov011_02282da4;
    Positions origins = data_ov011_02282d94;
    Positions places = data_ov011_02282d84;
    Ov011_02279a78 *data = &data_ov011_022908b8;
    Ov000Texture *texture;
    Ov000Object *obj;
    u32 i;
    Position *size;
    Position *origin;
    Position *place;

    data_ov011_022918b8.unkc30 = 0x67;
    obj = data_ov011_02291938;
    texture = func_ov011_02276658();
    size = sizes.unk0;
    origin = origins.unk0;
    place = places.unk0;
    for (i = 0; i < 2; obj++, size++, origin++, place++, i++) {
        func_ov000_021b926c(obj, texture);
        func_ov000_021b957c(obj, origin->x, origin->y, size->x, size->y);
        func_ov000_021b9514(obj, size->x, size->y);
        func_ov000_021b95a8(obj, place->x, place->y);
        func_ov000_021b952c(obj, data->unk1c30 + 1);
        func_ov000_021b9608(obj, 1);
        func_ov000_021b9620(obj, 1);
    }

    func_ov000_021b926c(&data->unk0, 0);
    func_ov000_021b957c(&data->unk0, 0, 0, 0x80000, 0xe000);
    func_ov000_021b9514(&data->unk0, 0x80000, 0xe000);
    func_ov000_021b9620(&data->unk0, 1);

    {
        Ov000Object *obj = data->unk108;
        u32 i;

        for (i = 0; i < 4; i++, obj++) {
            func_ov000_021b926c(obj, 0);
            func_ov000_021b9620(obj, 1);
        }
    }
    {
        Ov000Object *obj = data->unk478;
        u32 i;

        for (i = 0; i < 10; i++, obj++) {
            func_ov000_021b926c(obj, 0);
            func_ov000_021b9620(obj, 1);
        }
    }
    {
        Ov000Object *obj = data->unkd10;
        u32 i;

        for (i = 0; i < 4; i++, obj++) {
            func_ov000_021b926c(obj, 0);
            func_ov000_021b9620(obj, 1);
        }
    }
    {
        Ov000Object *obj = data->unk1238;
        u32 i;

        for (i = 0; i < 7; i++, obj++) {
            func_ov000_021b926c(obj, 0);
            func_ov000_021b952c(obj, 0x66);
            func_ov000_021b9620(obj, 1);
        }
    }
    {
        Ov000Object *obj = &data->unk183c;

        func_ov000_021b926c(obj, 0);
        func_ov000_021b952c(obj, 0x66);
        func_ov011_022762e4(obj, 0, 0x13, 0);
        func_ov000_021b95a8(obj, 0xe4000, 0xa4000);
    }
    {
        Ov000_021bafcc *cells;
        u32 k;
        Ov000Button *work;
        const Point *areas = data_ov011_02282a04;
        const Point *points = data_ov011_02283124.unkd40 == 0 ? data_ov011_022829e4 : data_ov011_022829f4;

        work = data->unk1918;
        for (k = 0; k < 4; k++, work++) {
            func_ov000_021b45d8(work, points[k].x, points[k].y, areas[k].x, areas[k].y);
            func_ov000_021b45c4(work, func_ov011_0227d140);
            func_ov000_021b45cc(work, data_ov011_022829dc[k].unk0, data_ov011_022829dc[k].unk1);
            work->id = k;
        }

        cells = &data->unk1968;
        func_ov000_021b8ee8(cells);
        func_ov000_021b8f60(cells, data_ov011_02282db4, data_ov011_02282dd0);
        {
            int i;

            for (i = 0; i < 5; i++) {
                func_ov000_021b8f20(cells, i, 0);
            }
        }
        {
            Ov000Texture *texture = func_ov000_021b75a4(0, func_02006cbc(data_ov011_02282dec, 4));
            Ov000_021bb0d0 *entry;
            u32 i;

            func_ov000_021b7108(texture);
            data->unk1980 = texture;
            entry = data->unk1984;
            for (i = 0; i < 3; i++, entry++) {
                func_ov000_021b90c8(entry, texture, cells, data_ov011_022829dc[i].unk0);
                func_ov000_021b95a8(&entry->unk4, (points[i].x - 1) << 12, points[i].y << 12);
                func_ov000_021b952c(&entry->unk4, 0x65);
            }
        }
    }
}
