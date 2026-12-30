#include "../game/ov011_shared.h"
#include "../game/ov000_object.h"

extern Ov000Object data_ov011_02291d2c[];
extern int func_ov011_0227ce64(void);
extern void func_ov011_0227c2dc(void);
extern void func_ov011_0227eeec(Ov011_0226a278 *);
extern void func_ov011_0227d844(void);

void func_ov011_0227bea4(void) {
    data_ov011_02292328.unk330_23 = func_ov011_0227ce64();
    data_ov011_02292328.unk330_0 = 5;
    func_ov011_0227c2dc();
    func_ov011_0227eeec((Ov011_0226a278 *)data_ov011_02291d2c);
    func_ov011_0227d844();
}
