#include "../game/ov000_object.h"
#include "../game/ov011_shared.h"
#include "../game/object3d.h"
#include "../game/ov000_shared.h"

typedef struct {
    const char *paths[1];
} PathList;

extern const PathList data_ov011_02280c50;
extern void *func_02006c8c(const char *path, int mode);
extern int func_ov000_021b7100(Ov000Texture *arg0);
extern Ov000Texture *func_ov000_021b81e4(Ov000Object *self);
extern void func_ov000_021b93dc(Ov000Object *model, Ov000Texture *res);
extern void func_ov000_021b9414(Ov000Object *model, int width, int height);
extern void func_ov000_021b947c(Ov000Object *model, int x, int y, int width, int height);
extern void func_ov000_021b94a8(Ov000Object *model, int x, int y);
extern void func_02038a68(Model *model, int value);
extern void func_ov000_021b7e30(Ov000Object *model);
extern void *func_ov000_021b6f08(void *arg);

int func_ov011_0227d368(int message) {
    PathList list = data_ov011_02280c50;
    Ov011_0227b6c8 *ptr = &data_ov011_02290328;
    Ov000Object *model = &ptr->unk0;
    char *res;
    int x;
    int y;

    switch (message) {
    case 1:
        ptr->unk1a00 = (void *)(void *)func_ov000_021b74a4(0, func_02006c8c(list.paths[0], 4));
        func_ov000_021b7100(ptr->unk1a00);
        break;
    case 2:
        x = ptr->unk232c_0;
        y = ptr->unk232c_9;
        res = (char *)func_ov000_021b81e4(model);
        func_ov000_021b93dc(model, (Ov000Texture *)ptr->unk1a00);
        func_ov000_021b947c(model, 0, 0, 0x100000, 0xa0000);
        func_ov000_021b9414(model, 0x100000, 0xa0000);
        func_ov000_021b94a8(model, x * 0x1000, y * 0x1000);
        func_ov000_021b942c(model, 6);
        func_02038a68(model->unk54, 0x7fff);
        ptr->unk1a00 = res;
        return 1;
    case 10:
        res = (char *)func_ov000_021b81e4(model);
        func_ov000_021b7e30(model);
        func_ov000_021b6f08(res);
        return 1;
    default:
        return 1;
    }
    return 0;
}
