#include "../game/ov011_shared.h"
#include "../game/ov000_curve.h"

extern int func_ov011_02279ae0(void);
extern unsigned short func_ov000_021b95d8(int arg0, int index);
extern int func_ov000_021bac44(int id, int index);
extern int func_ov000_021b9cd0(int arg0, int arg1, int arg2);
extern void func_ov011_0227956c(int index, int value);
extern int func_ov000_021ba634(int arg0, int arg1);
extern void func_ov011_02277ee0(void);
extern void func_ov011_02277f8c(int value);
extern int func_ov011_0227a730(void);
extern void func_ov011_02277dec(int value);

int func_ov011_022799e4(int from, int index, int to)
{
    Ov011_0226d06c *work = &data_ov011_02281ccc;
    int id;
    int value;

    if (to != -1 && from != to) {
        if (func_ov011_02279ae0()) {
            id = func_ov000_021b95d8(from, index);
        } else {
            id = func_ov000_021bac44(from, index);
        }
        if (func_ov000_021b9cd0(from, id, to) == 0) {
            func_ov011_0227956c(work->unkc9f4_16, 0);
            value = 2;
            if (func_ov000_021ba634(from, id) == 0) {
                value = 1;
            }
            if (func_ov011_02279ae0()) {
                func_ov011_02277ee0();
            } else {
                func_ov011_02277f8c(value);
            }
            func_ov011_0227a730();
            func_ov011_02277dec(func_ov000_021b4a28(&work->scroll));
            return 1;
        }
    }
    return 0;
}
