#include "../game/ov000_object.h"
#include "../game/ov011_work.h"
#include "../game/ov011_shared.h"
#include "../game/ov000_shared.h"

typedef struct {
    const char *paths[4];
} PathList;

typedef struct {
    u8 pad0[0x6900];
    Ov000Object unk6900;
    Ov000Texture *unk69dc;
    u8 pad69e0[4];
    int unk69e4_0 : 16;
    int unk69e4_16 : 9;
    int unk69e4_25 : 7;
    int unk69e8_0 : 9;
    int unk69e8_9 : 4;
    int unk69e8_13 : 19;
} Ov011_0227269cView;

extern const PathList data_ov011_02282bc8;

extern void *func_02006cbc(const char *path, int mode);
extern int func_ov000_021b7200(Ov000Texture *texture);
extern Ov000Texture *func_ov000_021b82e4(Ov000Object *model);
extern void func_ov000_021b94dc(Ov000Object *model, Ov000Texture *texture);
extern void func_ov000_021b9514(Ov000Object *model, int width, int height);
extern void func_ov000_021b957c(Ov000Object *model, int x, int y, int width, int height);
/* Its definition names only the first parameter; r1 and r2 are set for it here. */
extern void func_ov000_021b95a8(Ov000Object *model, int x, int y);
extern void func_ov000_021b9620(Ov000Object *model, u32 value);
extern void func_ov000_021b7f30(Ov000Object *model);
extern void *func_ov000_021b7008(void *arg);

int func_ov011_0227953c(Ov011_0227269c *record, int message)
{
    Ov011_0227269cView *list = (Ov011_0227269cView *)record;
    Ov011_0226d06c *work = &data_ov011_02283eac;
    Ov000Object *model = &list->unk6900;
    int index = data_ov011_0228feac.unk9f4_16 - 1 > 2 ? 2 : work->unkc9f4_16 - 1;
    int mode = data_ov011_02283124.unkd40;
    PathList paths = data_ov011_02282bc8;
    Ov000Texture *texture;
    int x;
    int y;

    if (mode == 2 && index != 0) {
        index = 3;
    }
    if (list->unk69e8_9 == index && message != 10) {
        return 1;
    }
    switch (message) {
    case 1:
        list->unk69dc = func_ov000_021b75a4(0, func_02006cbc(paths.paths[index], 4));
        func_ov000_021b7200(list->unk69dc);
        break;
    case 2:
        x = list->unk69e4_16;
        y = list->unk69e8_0;
        texture = func_ov000_021b82e4(model);
        func_ov000_021b94dc(model, list->unk69dc);
        func_ov000_021b957c(model, 0x30000, 0x10000, 0xc0000, 0x8f000);
        func_ov000_021b9514(model, 0xc0000, 0x90000);
        func_ov000_021b95a8(model, x << 12, y << 12);
        func_ov000_021b9620(model, 1);
        func_ov000_021b952c(model, 0x6a);
        list->unk69dc = texture;
        break;
    case 3:
        if (list->unk69dc != 0) {
            func_ov000_021b7020(list->unk69dc);
            list->unk69dc = 0;
        }
        list->unk69e8_9 = index;
        return 1;
    case 10:
        texture = func_ov000_021b82e4(model);
        func_ov000_021b7f30(model);
        func_ov000_021b7008(texture);
        break;
    default:
        return 1;
    }
    return 0;
}
