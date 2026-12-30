#include "../game/ov000_shared.h"
#include "../game/ov011_shared.h"

extern u8 data_ov011_02282a28[];
extern u8 data_ov011_02282a20[];
extern u32 func_ov000_021bafe4(void);
extern void func_ov011_0227e7d8(int param0, int param1);
extern u32 func_ov011_0227a090(void);

void func_ov011_0227da6c(void) {
    Ov011_0227b6c8 *ptr = &data_ov011_02292508;
    u32 index;

    if (func_ov000_021bafe4()) {
        switch (ptr->unk2330_13) {
        case 3:
            if (ptr->unk2330_18 == 7) {
                func_ov011_0227e7d8(ptr->unk2330_13, 0);
            } else {
                func_ov011_0227e7d8(ptr->unk2330_13, data_ov011_02282a28[ptr->unk2330_18]);
            }
            break;
        case 4:
            if (ptr->unk2330_18 == 7) {
                func_ov011_0227e7d8(ptr->unk2330_13, 0);
            } else {
                func_ov011_0227e7d8(ptr->unk2330_13, data_ov011_02282a20[ptr->unk2330_18]);
            }
            break;
        default:
            func_ov011_0227e7d8(ptr->unk2330_13, ptr->unk2330_18);
            break;
        }
    } else {
        ptr->unk2330_18 = ptr->unk2330_13 = ptr->unk2330_23 = 0;
        func_ov011_0227e7d8(0, 0);
    }
    ptr->unk2330_9 = func_ov000_021bc878(func_ov011_0227a090() - 1)->unk0_0;
    index = ptr->unk2330_9 - 1;
    func_ov011_0227e7d8(1, index % 3 * 3 + index / 3 + 1);
}
