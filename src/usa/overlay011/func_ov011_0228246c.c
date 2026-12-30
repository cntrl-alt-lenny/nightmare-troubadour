#include "../game/ov000_object.h"
#include "../game/ov011_shared.h"
#include "../game/ov000_shared.h"

typedef struct {
    const char *paths[1];
} PathList;

extern const PathList data_ov011_02283090;
extern Ov000Object data_ov011_02294920;
extern Ov000Object data_ov011_02295360;

extern void *func_02006cbc(const char *path, int mode);
extern int func_ov000_021b7200(Ov000Texture *texture);
extern Ov000Texture *func_ov000_021b82e4(Ov000Object *model);
extern void func_ov000_021b94dc(Ov000Object *model, Ov000Texture *res);
extern void func_ov000_021b9514(Ov000Object *model, int width, int height);
extern void func_ov000_021b957c(Ov000Object *model, int x, int y, int width, int height);
extern void func_ov000_021b95a8(Ov000Object *model, int x, int y);
extern int func_ov011_022762e4(Ov000Object *model, int arg1, int index, int arg3);
extern void func_ov000_021b7f30(Ov000Object *model);
extern void *func_ov000_021b7008(void *arg);

int func_ov011_0228246c(int state) {
    PathList list = data_ov011_02283090;
    Ov011_0227da00 *ptr = &data_ov011_02294840;
    Ov000Object *model1 = &data_ov011_02294920;
    Ov000Object *model2 = &data_ov011_02295360;
    Ov000Texture *texture;
    int x;
    int y;

    switch (state) {
    case 1:
        ptr->unkdc = func_ov000_021b75a4(0, func_02006cbc(list.paths[0], 4));
        func_ov000_021b7200(ptr->unkdc);
        break;
    case 2:
        x = ptr->unkc00_0;
        y = ptr->unkc00_8;
        texture = func_ov000_021b82e4(&ptr->unk0);
        func_ov000_021b94dc(&ptr->unk0, ptr->unkdc);
        func_ov000_021b957c(&ptr->unk0, 0, 0, 0x100000, 0xa1000);
        func_ov000_021b9514(&ptr->unk0, 0x100000, 0xa1000);
        func_ov000_021b95a8(&ptr->unk0, x << 12, (y << 12) - 0x800);
        func_ov000_021b952c(&ptr->unk0, 8);
        func_ov000_021b94dc(model1, ptr->unkdc);
        func_ov000_021b957c(model1, 0, 0xa0800, 0x100000, 0x18000);
        func_ov000_021b9514(model1, 0x100000, 0x18000);
        func_ov000_021b95a8(&ptr->unke0, 0x100000, (ptr->unkbfc_0 * 0x1a + 0x18) << 12);
        func_ov000_021b952c(model1, 8);
        func_ov011_022762e4(model2, 0, 0x2c, 0);
        func_ov000_021b95a8(model2, 0x10000, 0x18000);
        func_ov000_021b952c(model2, 7);
        ptr->unkdc = texture;
        ptr->unkc00_16 = 1;
        return 1;
    case 10:
        texture = func_ov000_021b82e4(&ptr->unk0);
        func_ov000_021b7f30(&ptr->unk0);
        func_ov000_021b7008(texture);
        func_ov000_021b82e4(model1);
        func_ov000_021b7f30(model1);
        func_ov000_021b82e4(model2);
        func_ov000_021b7f30(model2);
        ptr->unkc00_16 = 0;
        return 1;
    default:
        return 1;
    }
    return 0;
}
