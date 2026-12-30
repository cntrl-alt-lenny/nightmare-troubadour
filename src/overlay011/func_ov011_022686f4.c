#include "game/ov000_object.h"
#include "game/ov011_shared.h"

typedef struct {
    const char *paths[1];
} PathList;

extern const PathList data_ov011_0226bff0;
extern Ov011_0227b6c8 data_ov011_0227b6c8;
extern void *func_02006d98(const char *path, int mode);
extern Ov000Texture *func_ov000_021b9650(int unk0, void *file);
extern int func_ov000_021b92ac(Ov000Texture *arg0);
extern Ov000Texture *func_ov000_021ba390(Ov000Object *self);
extern void func_ov000_021bb588(Ov000Object *model, Ov000Texture *res);
extern void func_ov000_021bb5c0(Ov000Object *model, int width, int height);
extern void func_ov000_021bb628(Ov000Object *model, int x, int y, int width, int height);
extern void func_ov000_021bb654(Ov000Object *model, int x, int y);
extern void func_ov000_021bb5d8(Ov000Object *model, int value);
extern void func_0203abf4(void *obj, int value);
extern void func_ov000_021b9fdc(Ov000Object *model);
extern void *func_ov000_021b90b4(void *arg);

int func_ov011_022686f4(int message) {
    PathList list = data_ov011_0226bff0;
    Ov011_0227b6c8 *ptr = &data_ov011_0227b6c8;
    Ov000Object *model = &ptr->unk0;
    char *res;
    int x;
    int y;

    switch (message) {
    case 1:
        ptr->unk1a00 = (void *)(void *)func_ov000_021b9650(0, func_02006d98(list.paths[0], 4));
        func_ov000_021b92ac(ptr->unk1a00);
        break;
    case 2:
        x = ptr->unk232c_0;
        y = ptr->unk232c_9;
        res = (char *)func_ov000_021ba390(model);
        func_ov000_021bb588(model, (Ov000Texture *)ptr->unk1a00);
        func_ov000_021bb628(model, 0, 0, 0x100000, 0xa0000);
        func_ov000_021bb5c0(model, 0x100000, 0xa0000);
        func_ov000_021bb654(model, x * 0x1000, y * 0x1000);
        func_ov000_021bb5d8(model, 6);
        func_0203abf4(model->unk54, 0x7fff);
        ptr->unk1a00 = res;
        return 1;
    case 10:
        res = (char *)func_ov000_021ba390(model);
        func_ov000_021b9fdc(model);
        func_ov000_021b90b4(res);
        return 1;
    default:
        return 1;
    }
    return 0;
}
