#include "../game/ov011_shared.h"
#include "../game/ov000_curve.h"

extern struct SoundEntry *func_0202d528(int sound, int slot, int value, int flags);

struct SoundEntry;

extern int func_ov011_02277e20(void);
extern void func_ov011_02277fc0(void);
extern void func_ov011_022781a8(int value);
extern u32 func_ov011_02277e98(void);
extern void func_ov011_02277f08(void);
extern int func_ov011_0227a730(void);
extern void func_ov011_0227956c(int index, int value);
extern int func_ov011_02277e7c(void);
extern void func_ov011_02279b2c(void);
extern void func_ov011_02277f8c(int value);
extern void func_ov011_02277ee0(void);
extern void func_ov011_02277dec(int value);
extern int func_ov011_022782bc(Ov011_0226d06c *data, int value);
extern void func_ov011_02276bf4(void);

int func_ov011_02276a2c(void)
{
    Ov011_0226d06c *data = &data_ov011_02281ccc;
    void *list;
    int step;
    int done;

    if (func_ov011_02277e20() == 0) {
        func_ov011_02277fc0();
    }
    func_ov011_022781a8(data->unkc9f4_22);
    if (func_ov011_02277e98() != 0 && func_ov011_02277e20() == 0) {
        if (data->unkc9f4_19 != data->unkc9f4_16) {
            data->unkc9f4_19 = data->unkc9f4_16;
            func_ov011_02277f08();
            func_ov011_0227a730();
            func_ov011_0227956c(data->unkc9f4_16, 1);
            data->unkc9f4_29 = 1;
            func_0202d528(0x35, -1, 0, 1);
        }
        func_ov011_02277e7c();
        func_ov011_02279b2c();
    }
    list = &data->scroll;
    if ((data->unkc9f4_0 != func_ov000_021b4a28(list) || data->unkc9f4_29) && func_ov011_02277e20() == 0) {
        switch (data->unkc9ec_16) {
        case 0:
        case 1:
            func_ov011_02277f8c(0);
            break;
        case 2:
        case 3:
            func_ov011_02277ee0();
            break;
        }
        func_ov011_02277dec(func_ov000_021b4a28(list));
        data->unkc9f4_29 = 0;
    }
    step = data->unkc9f0_4;
    if (step > 0) {
        done = 0;
        done |= func_ov011_022782bc(data, step);
        if (done == 1) {
            step = 0;
        } else {
            step++;
        }
        data->unkc9f0_4 = (u8)step;
    }
    func_ov011_02276bf4();
    return 1;
}
