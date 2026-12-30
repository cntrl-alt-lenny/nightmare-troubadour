#include "game/ov000_object.h"
#include "game/ov011_shared.h"

typedef struct {
    Ov000Object unk0[3];
    Ov000Texture *unk294;
} Ov011_02279088;

extern Ov011_0227906c data_ov011_0227906c;
extern int data_ov011_0226c2e4[];
extern Ov000Object data_ov011_02279088[];
extern Ov011_0226d06c data_ov011_0226d06c;
extern const char data_ov011_0226be74[];
extern const char data_ov011_0226be8c[];
extern const char data_ov011_0226bea4[];
extern const char data_ov011_0226bebc[];
extern const char data_ov011_0226bed8[];
extern const char data_ov011_0226bef4[];
extern const char data_ov011_0226bf10[];

extern void *func_02006d98(const char *path, int mode);
extern Ov000Texture *func_ov000_021b9650(int unk0, void *file);
extern int func_ov000_021b92ac(Ov000Texture *texture);
extern Ov000Texture *func_ov000_021ba390(Ov000Object *model);
/* The sources of some of these declare fewer parameters, but the registers
   are set here and handed on. */
extern void func_ov000_021bb588(Ov000Object *model, Ov000Texture *texture);
extern void func_ov000_021bb628(Ov000Object *model, int x, int y, int width, int height);
extern void func_ov000_021bb5c0(Ov000Object *model, int x, int y);
extern void func_ov000_021bb654(Ov000Object *model, int x, int y);
extern void func_ov000_021bb5d8(Ov000Object *model, int value);
extern int func_ov011_0225f2c4(Ov000Object *model, int arg1, int index, int arg3);
extern int func_ov000_021b90cc(Ov000Texture *texture);

int func_ov011_0226347c(Ov011_0226d06c *arg0, int step) {
    Ov011_02279088 *work = (Ov011_02279088 *)data_ov011_02279088;
    Ov000Object *model = &work->unk0[2];
    Ov011_0226d06c *state = &data_ov011_0226d06c;
    int index = data_ov011_0227906c.unk9f4_16 - 1 > 2 ? 2 : state->unkc9f4_16 - 1;
    const char *paths[3];
    Ov000Texture *texture;

    switch (data_ov011_0226c2e4[0x350]) {
    case 0:
        paths[0] = data_ov011_0226be74;
        paths[1] = data_ov011_0226be8c;
        paths[2] = data_ov011_0226bea4;
        break;
    case 1:
        paths[0] = data_ov011_0226be74;
        paths[1] = data_ov011_0226bebc;
        paths[2] = data_ov011_0226bed8;
        break;
    case 2:
        paths[0] = data_ov011_0226bef4;
        paths[1] = data_ov011_0226be8c;
        paths[2] = data_ov011_0226bf10;
        break;
    }
    switch (step) {
    case 1:
        work->unk294 = func_ov000_021b9650(0, func_02006d98(paths[index], 4));
        func_ov000_021b92ac(work->unk294);
        break;
    case 2:
        texture = func_ov000_021ba390(&work->unk0[0]);
        func_ov000_021bb588(&work->unk0[0], work->unk294);
        func_ov000_021bb628(&work->unk0[0], 0, 0x10000, 0x100000, 0x90000);
        func_ov000_021bb5c0(&work->unk0[0], 0x100000, 0x90000);
        func_ov000_021bb654(&work->unk0[0], 0, 0x10000);
        func_ov000_021bb5d8(&work->unk0[0], 0x6f);
        if (data_ov011_0226c2e4[0x350] == 0 || data_ov011_0226c2e4[0x350] == 2) {
            func_ov011_0225f2c4(model, 0, 0x2b, 0);
            func_ov000_021bb654(model, 0x1a000, 0x2a000);
            func_ov000_021bb5d8(model, 0x6d);
        }
        work->unk294 = texture;
        break;
    case 3:
        if (work->unk294 != 0) {
            func_ov000_021b90cc(work->unk294);
            work->unk294 = 0;
        }
        return 1;
    default:
        return 1;
    }
    return 0;
}
