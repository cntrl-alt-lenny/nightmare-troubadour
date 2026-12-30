#include "../game/ov000_shared.h"
#include "../game/ov011_shared.h"

extern u8 data_ov011_02280848[];
extern u8 data_ov011_02280840[];
extern u32 func_ov000_021baee4(void);
extern void func_ov011_0227c5f8(int param0, int param1);
extern u32 func_ov011_02277eb0(void);

void func_ov011_0227b88c(void) {
    Ov011_0227b6c8 *ptr = &data_ov011_02290328;
    u32 index;

    if (func_ov000_021baee4()) {
        switch (ptr->unk2330_13) {
        case 3:
            if (ptr->unk2330_18 == 7) {
                func_ov011_0227c5f8(ptr->unk2330_13, 0);
            } else {
                func_ov011_0227c5f8(ptr->unk2330_13, data_ov011_02280848[ptr->unk2330_18]);
            }
            break;
        case 4:
            if (ptr->unk2330_18 == 7) {
                func_ov011_0227c5f8(ptr->unk2330_13, 0);
            } else {
                func_ov011_0227c5f8(ptr->unk2330_13, data_ov011_02280840[ptr->unk2330_18]);
            }
            break;
        default:
            func_ov011_0227c5f8(ptr->unk2330_13, ptr->unk2330_18);
            break;
        }
    } else {
        ptr->unk2330_18 = ptr->unk2330_13 = ptr->unk2330_23 = 0;
        func_ov011_0227c5f8(0, 0);
    }
    ptr->unk2330_9 = func_ov000_021bc77c(func_ov011_02277eb0() - 1)->unk0_0;
    index = ptr->unk2330_9 - 1;
    func_ov011_0227c5f8(1, index % 3 * 3 + index / 3 + 1);
}
