#include "../game/ov000_object.h"
#include "../game/ov011_shared.h"
#include "../game/ov000_shared.h"

typedef struct {
    const char *paths[1];
} PathList;

extern const PathList data_ov011_02280eb0;
extern Ov000Object data_ov011_02292740;
extern Ov000Object data_ov011_02293180;

extern void *func_02006c8c(const char *path, int mode);
extern int func_ov000_021b7100(Ov000Texture *texture);
extern Ov000Texture *func_ov000_021b81e4(Ov000Object *model);
extern void func_ov000_021b93dc(Ov000Object *model, Ov000Texture *res);
extern void func_ov000_021b9414(Ov000Object *model, int width, int height);
extern void func_ov000_021b947c(Ov000Object *model, int x, int y, int width, int height);
extern void func_ov000_021b94a8(Ov000Object *model, int x, int y);
extern int func_ov011_02274104(Ov000Object *model, int arg1, int index, int arg3);
extern void func_ov000_021b7e30(Ov000Object *model);
extern void *func_ov000_021b6f08(void *arg);

int func_ov011_0228028c(int state) {
    PathList list = data_ov011_02280eb0;
    Ov011_0227da00 *ptr = &data_ov011_02292660;
    Ov000Object *model1 = &data_ov011_02292740;
    Ov000Object *model2 = &data_ov011_02293180;
    Ov000Texture *texture;
    int x;
    int y;

    switch (state) {
    case 1:
        ptr->unkdc = func_ov000_021b74a4(0, func_02006c8c(list.paths[0], 4));
        func_ov000_021b7100(ptr->unkdc);
        break;
    case 2:
        x = ptr->unkc00_0;
        y = ptr->unkc00_8;
        texture = func_ov000_021b81e4(&ptr->unk0);
        func_ov000_021b93dc(&ptr->unk0, ptr->unkdc);
        func_ov000_021b947c(&ptr->unk0, 0, 0, 0x100000, 0xa1000);
        func_ov000_021b9414(&ptr->unk0, 0x100000, 0xa1000);
        func_ov000_021b94a8(&ptr->unk0, x << 12, (y << 12) - 0x800);
        func_ov000_021b942c(&ptr->unk0, 8);
        func_ov000_021b93dc(model1, ptr->unkdc);
        func_ov000_021b947c(model1, 0, 0xa0800, 0x100000, 0x18000);
        func_ov000_021b9414(model1, 0x100000, 0x18000);
        func_ov000_021b94a8(&ptr->unke0, 0x100000, (ptr->unkbfc_0 * 0x1a + 0x18) << 12);
        func_ov000_021b942c(model1, 8);
        func_ov011_02274104(model2, 0, 0x2c, 0);
        func_ov000_021b94a8(model2, 0x10000, 0x18000);
        func_ov000_021b942c(model2, 7);
        ptr->unkdc = texture;
        ptr->unkc00_16 = 1;
        return 1;
    case 10:
        texture = func_ov000_021b81e4(&ptr->unk0);
        func_ov000_021b7e30(&ptr->unk0);
        func_ov000_021b6f08(texture);
        func_ov000_021b81e4(model1);
        func_ov000_021b7e30(model1);
        func_ov000_021b81e4(model2);
        func_ov000_021b7e30(model2);
        ptr->unkc00_16 = 0;
        return 1;
    default:
        return 1;
    }
    return 0;
}
