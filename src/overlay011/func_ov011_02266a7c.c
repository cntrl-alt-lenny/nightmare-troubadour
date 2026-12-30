#include "game/ov000_shared.h"
#include "game/ov011_shared.h"

extern Ov011_0227b6c8 data_ov011_0227b6c8;
extern u8 data_ov011_0226bbd4[];
extern u8 data_ov011_0226bbcc[];
extern u32 func_ov000_021bd090(void);
extern void func_ov011_022677e8(int param0, int param1);
extern u32 func_ov011_02263070(void);
extern Ov000_021be924 *func_ov000_021be924(int index);

void func_ov011_02266a7c(void) {
    Ov011_0227b6c8 *ptr = &data_ov011_0227b6c8;
    u32 index;

    if (func_ov000_021bd090()) {
        switch (ptr->unk2330_13) {
        case 3:
            if (ptr->unk2330_18 == 7) {
                func_ov011_022677e8(ptr->unk2330_13, 0);
            } else {
                func_ov011_022677e8(ptr->unk2330_13, data_ov011_0226bbd4[ptr->unk2330_18]);
            }
            break;
        case 4:
            if (ptr->unk2330_18 == 7) {
                func_ov011_022677e8(ptr->unk2330_13, 0);
            } else {
                func_ov011_022677e8(ptr->unk2330_13, data_ov011_0226bbcc[ptr->unk2330_18]);
            }
            break;
        default:
            func_ov011_022677e8(ptr->unk2330_13, ptr->unk2330_18);
            break;
        }
    } else {
        ptr->unk2330_18 = ptr->unk2330_13 = ptr->unk2330_23 = 0;
        func_ov011_022677e8(0, 0);
    }
    ptr->unk2330_9 = func_ov000_021be924(func_ov011_02263070() - 1)->unk0_0;
    index = ptr->unk2330_9 - 1;
    func_ov011_022677e8(1, index % 3 * 3 + index / 3 + 1);
}
