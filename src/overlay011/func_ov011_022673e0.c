#include "game/ov011_shared.h"

extern Ov011_0227c6c8 data_ov011_0227c6c8;
extern Ov011_0227b6c8 data_ov011_0227b6c8;
extern int func_ov011_02268128(void);
extern void func_ov011_02267510(void);
extern void func_ov011_02268bd0(void);

void func_ov011_022673e0(void) {
    Ov011_0227b6c8 *ptr = &data_ov011_0227b6c8;
    u32 row = data_ov011_0227c6c8.unkd74_1;
    u32 column = data_ov011_0227c6c8.unkd74_5;

    if (row == 1) {
        if (func_ov011_02268128() != 0) {
            ptr->unk2330_9 = func_ov011_02268128();
        }
        func_ov011_02268bd0();
        return;
    }
    ptr->unk2330_13 = row;
    ptr->unk2330_18 = func_ov011_02268128();
    ptr->unk2330_23 = 0;
    if (row == 2 && column != 0) {
        ptr->unk2330_0 = 6;
        ptr->unk1d74_9 = 0;
        func_ov011_02267510();
    }
    func_ov011_02268bd0();
}
