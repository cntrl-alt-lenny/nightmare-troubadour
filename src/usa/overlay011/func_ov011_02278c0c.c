#include "../game/ov011_shared.h"
#include "../game/ov000_curve.h"

extern struct SoundEntry *func_0202d568(int sound, int slot, int value, int flags);

struct SoundEntry;

extern int func_ov011_0227a000(void);
extern void func_ov011_0227a1a0(void);
extern void func_ov011_0227a388(int value);
extern u32 func_ov011_0227a078(void);
extern void func_ov011_0227a0e8(void);
extern int func_ov011_0227c910(void);
extern void func_ov011_0227b74c(int index, int value);
extern int func_ov011_0227a05c(void);
extern void func_ov011_0227bd0c(void);
extern void func_ov011_0227a16c(int value);
extern void func_ov011_0227a0c0(void);
extern void func_ov011_02279fcc(int value);
extern int func_ov011_0227a49c(Ov011_0226d06c *data, int value);
extern void func_ov011_02278dd4(void);

int func_ov011_02278c0c(void)
{
    Ov011_0226d06c *data = &data_ov011_02283eac;
    void *list;
    int step;
    int done;

    if (func_ov011_0227a000() == 0) {
        func_ov011_0227a1a0();
    }
    func_ov011_0227a388(data->unkc9f4_22);
    if (func_ov011_0227a078() != 0 && func_ov011_0227a000() == 0) {
        if (data->unkc9f4_19 != data->unkc9f4_16) {
            data->unkc9f4_19 = data->unkc9f4_16;
            func_ov011_0227a0e8();
            func_ov011_0227c910();
            func_ov011_0227b74c(data->unkc9f4_16, 1);
            data->unkc9f4_29 = 1;
            func_0202d568(0x35, -1, 0, 1);
        }
        func_ov011_0227a05c();
        func_ov011_0227bd0c();
    }
    list = &data->scroll;
    if ((data->unkc9f4_0 != func_ov000_021b4b28(list) || data->unkc9f4_29) && func_ov011_0227a000() == 0) {
        switch (data->unkc9ec_16) {
        case 0:
        case 1:
            func_ov011_0227a16c(0);
            break;
        case 2:
        case 3:
            func_ov011_0227a0c0();
            break;
        }
        func_ov011_02279fcc(func_ov000_021b4b28(list));
        data->unkc9f4_29 = 0;
    }
    step = data->unkc9f0_4;
    if (step > 0) {
        done = 0;
        done |= func_ov011_0227a49c(data, step);
        if (done == 1) {
            step = 0;
        } else {
            step++;
        }
        data->unkc9f0_4 = (u8)step;
    }
    func_ov011_02278dd4();
    return 1;
}
