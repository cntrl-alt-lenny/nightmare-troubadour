#include "../game/ov000_object.h"
#include "../game/ov011_shared.h"
#include "../game/ov011_work.h"
#include "../game/ov000_shared.h"

typedef struct {
    Ov000Object unk0[3];
    Ov000Texture *unk294;
} Ov011_02279088;

extern Ov000Object data_ov011_0228dce8[];
extern const char data_ov011_02280ad4[];
extern const char data_ov011_02280aec[];
extern const char data_ov011_02280b04[];
extern const char data_ov011_02280b1c[];
extern const char data_ov011_02280b38[];
extern const char data_ov011_02280b54[];
extern const char data_ov011_02280b70[];

extern void *func_02006c8c(const char *path, int mode);
extern int func_ov000_021b7100(Ov000Texture *texture);
extern Ov000Texture *func_ov000_021b81e4(Ov000Object *model);
/* The sources of some of these declare fewer parameters, but the registers
   are set here and handed on. */
extern void func_ov000_021b93dc(Ov000Object *model, Ov000Texture *texture);
extern void func_ov000_021b947c(Ov000Object *model, int x, int y, int width, int height);
extern void func_ov000_021b9414(Ov000Object *model, int x, int y);
extern void func_ov000_021b94a8(Ov000Object *model, int x, int y);
extern int func_ov011_02274104(Ov000Object *model, int arg1, int index, int arg3);

int func_ov011_022782bc(Ov011_0226d06c *arg0, int step) {
    Ov011_02279088 *work = (Ov011_02279088 *)data_ov011_0228dce8;
    Ov000Object *model = &work->unk0[2];
    Ov011_0226d06c *state = &data_ov011_02281ccc;
    int index = data_ov011_0228dccc.unk9f4_16 - 1 > 2 ? 2 : state->unkc9f4_16 - 1;
    const char *paths[3];
    Ov000Texture *texture;

    switch (data_ov011_02280f44.unkd40) {
    case 0:
        paths[0] = data_ov011_02280ad4;
        paths[1] = data_ov011_02280aec;
        paths[2] = data_ov011_02280b04;
        break;
    case 1:
        paths[0] = data_ov011_02280ad4;
        paths[1] = data_ov011_02280b1c;
        paths[2] = data_ov011_02280b38;
        break;
    case 2:
        paths[0] = data_ov011_02280b54;
        paths[1] = data_ov011_02280aec;
        paths[2] = data_ov011_02280b70;
        break;
    }
    switch (step) {
    case 1:
        work->unk294 = func_ov000_021b74a4(0, func_02006c8c(paths[index], 4));
        func_ov000_021b7100(work->unk294);
        break;
    case 2:
        texture = func_ov000_021b81e4(&work->unk0[0]);
        func_ov000_021b93dc(&work->unk0[0], work->unk294);
        func_ov000_021b947c(&work->unk0[0], 0, 0x10000, 0x100000, 0x90000);
        func_ov000_021b9414(&work->unk0[0], 0x100000, 0x90000);
        func_ov000_021b94a8(&work->unk0[0], 0, 0x10000);
        func_ov000_021b942c(&work->unk0[0], 0x6f);
        if (data_ov011_02280f44.unkd40 == 0 || data_ov011_02280f44.unkd40 == 2) {
            func_ov011_02274104(model, 0, 0x2b, 0);
            func_ov000_021b94a8(model, 0x1a000, 0x2a000);
            func_ov000_021b942c(model, 0x6d);
        }
        work->unk294 = texture;
        break;
    case 3:
        if (work->unk294 != 0) {
            func_ov000_021b6f20(work->unk294);
            work->unk294 = 0;
        }
        return 1;
    default:
        return 1;
    }
    return 0;
}
