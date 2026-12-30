#include "../game/ov011_shared.h"
#include "../game/ov000_curve.h"

extern int func_ov011_0227bcc0(void);
extern unsigned short func_ov000_021b96d8(int arg0, int index);
extern int func_ov000_021bad44(int id, int index);
extern int func_ov000_021b9dd0(int arg0, int arg1, int arg2);
extern void func_ov011_0227b74c(int index, int value);
extern int func_ov000_021ba734(int arg0, int arg1);
extern void func_ov011_0227a0c0(void);
extern void func_ov011_0227a16c(int value);
extern int func_ov011_0227c910(void);
extern void func_ov011_02279fcc(int value);

int func_ov011_0227bbc4(int from, int index, int to)
{
    Ov011_0226d06c *work = &data_ov011_02283eac;
    int id;
    int value;

    if (to != -1 && from != to) {
        if (func_ov011_0227bcc0()) {
            id = func_ov000_021b96d8(from, index);
        } else {
            id = func_ov000_021bad44(from, index);
        }
        if (func_ov000_021b9dd0(from, id, to) == 0) {
            func_ov011_0227b74c(work->unkc9f4_16, 0);
            value = 2;
            if (func_ov000_021ba734(from, id) == 0) {
                value = 1;
            }
            if (func_ov011_0227bcc0()) {
                func_ov011_0227a0c0();
            } else {
                func_ov011_0227a16c(value);
            }
            func_ov011_0227c910();
            func_ov011_02279fcc(func_ov000_021b4b28(&work->scroll));
            return 1;
        }
    }
    return 0;
}
