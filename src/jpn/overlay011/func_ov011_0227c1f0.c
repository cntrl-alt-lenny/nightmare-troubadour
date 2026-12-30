#include "../game/ov011_shared.h"

extern int func_ov011_0227ce64(void);
extern void func_ov011_0227c320(void);
extern void func_ov011_0227d844(void);

void func_ov011_0227c1f0(void) {
    Ov011_0227b6c8 *ptr = &data_ov011_02290328;
    u32 row = data_ov011_02291328.unkd74_1;
    u32 column = data_ov011_02291328.unkd74_5;

    if (row == 1) {
        if (func_ov011_0227ce64() != 0) {
            ptr->unk2330_9 = func_ov011_0227ce64();
        }
        func_ov011_0227d844();
        return;
    }
    ptr->unk2330_13 = row;
    ptr->unk2330_18 = func_ov011_0227ce64();
    ptr->unk2330_23 = 0;
    if (row == 2 && column != 0) {
        ptr->unk2330_0 = 6;
        ptr->unk1d74_9 = 0;
        func_ov011_0227c320();
    }
    func_ov011_0227d844();
}
