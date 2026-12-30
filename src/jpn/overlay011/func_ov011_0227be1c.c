#include "../game/ov011_shared.h"
#include "../game/ov000_object.h"

extern Ov000Object data_ov011_02291d2c[];
extern int func_ov011_0227ce64(void);
extern void func_ov011_0227c2dc(void);
extern void func_ov011_0227eeec(Ov011_0226a278 *);
extern void func_ov011_0227d844(void);

void func_ov011_0227be1c(void) {
    data_ov011_02291328.unkd74_5 = 0;
    data_ov011_02291328.unkd74_9 = 0;
    data_ov011_02292328.unk330_0 = 5;
    data_ov011_02292328.unk330_18 = func_ov011_0227ce64();
    data_ov011_02292328.unk330_23 = 0;
    func_ov011_0227c2dc();
    func_ov011_0227eeec((Ov011_0226a278 *)data_ov011_02291d2c);
    func_ov011_0227d844();
}
