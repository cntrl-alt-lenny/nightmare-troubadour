#include "../game/ov000_object.h"
#include "../game/ov011_shared.h"
#include "../game/object3d.h"
#include "../game/ov000_shared.h"

typedef struct {
    const char *paths[1];
} PathList;

extern const PathList data_ov011_02282e30;
extern void *func_02006cbc(const char *path, int mode);
extern int func_ov000_021b7200(Ov000Texture *arg0);
extern Ov000Texture *func_ov000_021b82e4(Ov000Object *self);
extern void func_ov000_021b94dc(Ov000Object *model, Ov000Texture *res);
extern void func_ov000_021b9514(Ov000Object *model, int width, int height);
extern void func_ov000_021b957c(Ov000Object *model, int x, int y, int width, int height);
extern void func_ov000_021b95a8(Ov000Object *model, int x, int y);
extern void func_02038aa8(Model *model, int value);
extern void func_ov000_021b7f30(Ov000Object *model);
extern void *func_ov000_021b7008(void *arg);

int func_ov011_0227f548(int message) {
    PathList list = data_ov011_02282e30;
    Ov011_0227b6c8 *ptr = &data_ov011_02292508;
    Ov000Object *model = &ptr->unk0;
    char *res;
    int x;
    int y;

    switch (message) {
    case 1:
        ptr->unk1a00 = (void *)(void *)func_ov000_021b75a4(0, func_02006cbc(list.paths[0], 4));
        func_ov000_021b7200(ptr->unk1a00);
        break;
    case 2:
        x = ptr->unk232c_0;
        y = ptr->unk232c_9;
        res = (char *)func_ov000_021b82e4(model);
        func_ov000_021b94dc(model, (Ov000Texture *)ptr->unk1a00);
        func_ov000_021b957c(model, 0, 0, 0x100000, 0xa0000);
        func_ov000_021b9514(model, 0x100000, 0xa0000);
        func_ov000_021b95a8(model, x * 0x1000, y * 0x1000);
        func_ov000_021b952c(model, 6);
        func_02038aa8(model->unk54, 0x7fff);
        ptr->unk1a00 = res;
        return 1;
    case 10:
        res = (char *)func_ov000_021b82e4(model);
        func_ov000_021b7f30(model);
        func_ov000_021b7008(res);
        return 1;
    default:
        return 1;
    }
    return 0;
}
