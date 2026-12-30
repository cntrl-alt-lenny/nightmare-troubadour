#include "../game/ov000_object.h"
#include "../game/ov011_shared.h"
#include "../game/ov011_work.h"
#include "../game/ov000_shared.h"

typedef struct {
    Ov000Object unk0[3];
    Ov000Texture *unk294;
} Ov011_02279088;

extern Ov000Object data_ov011_0228fec8[];
extern const char data_ov011_02282cb4[];
extern const char data_ov011_02282ccc[];
extern const char data_ov011_02282ce4[];
extern const char data_ov011_02282cfc[];
extern const char data_ov011_02282d18[];
extern const char data_ov011_02282d34[];
extern const char data_ov011_02282d50[];

extern void *func_02006cbc(const char *path, int mode);
extern int func_ov000_021b7200(Ov000Texture *texture);
extern Ov000Texture *func_ov000_021b82e4(Ov000Object *model);
/* The sources of some of these declare fewer parameters, but the registers
   are set here and handed on. */
extern void func_ov000_021b94dc(Ov000Object *model, Ov000Texture *texture);
extern void func_ov000_021b957c(Ov000Object *model, int x, int y, int width, int height);
extern void func_ov000_021b9514(Ov000Object *model, int x, int y);
extern void func_ov000_021b95a8(Ov000Object *model, int x, int y);
extern int func_ov011_022762e4(Ov000Object *model, int arg1, int index, int arg3);

int func_ov011_0227a49c(Ov011_0226d06c *arg0, int step) {
    Ov011_02279088 *work = (Ov011_02279088 *)data_ov011_0228fec8;
    Ov000Object *model = &work->unk0[2];
    Ov011_0226d06c *state = &data_ov011_02283eac;
    int index = data_ov011_0228feac.unk9f4_16 - 1 > 2 ? 2 : state->unkc9f4_16 - 1;
    const char *paths[3];
    Ov000Texture *texture;

    switch (data_ov011_02283124.unkd40) {
    case 0:
        paths[0] = data_ov011_02282cb4;
        paths[1] = data_ov011_02282ccc;
        paths[2] = data_ov011_02282ce4;
        break;
    case 1:
        paths[0] = data_ov011_02282cb4;
        paths[1] = data_ov011_02282cfc;
        paths[2] = data_ov011_02282d18;
        break;
    case 2:
        paths[0] = data_ov011_02282d34;
        paths[1] = data_ov011_02282ccc;
        paths[2] = data_ov011_02282d50;
        break;
    }
    switch (step) {
    case 1:
        work->unk294 = func_ov000_021b75a4(0, func_02006cbc(paths[index], 4));
        func_ov000_021b7200(work->unk294);
        break;
    case 2:
        texture = func_ov000_021b82e4(&work->unk0[0]);
        func_ov000_021b94dc(&work->unk0[0], work->unk294);
        func_ov000_021b957c(&work->unk0[0], 0, 0x10000, 0x100000, 0x90000);
        func_ov000_021b9514(&work->unk0[0], 0x100000, 0x90000);
        func_ov000_021b95a8(&work->unk0[0], 0, 0x10000);
        func_ov000_021b952c(&work->unk0[0], 0x6f);
        if (data_ov011_02283124.unkd40 == 0 || data_ov011_02283124.unkd40 == 2) {
            func_ov011_022762e4(model, 0, 0x2b, 0);
            func_ov000_021b95a8(model, 0x1a000, 0x2a000);
            func_ov000_021b952c(model, 0x6d);
        }
        work->unk294 = texture;
        break;
    case 3:
        if (work->unk294 != 0) {
            func_ov000_021b7020(work->unk294);
            work->unk294 = 0;
        }
        return 1;
    default:
        return 1;
    }
    return 0;
}
