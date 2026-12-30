#include "../game/ov011_shared.h"
#include "../game/ov000_shared.h"

extern void func_ov000_021bb234(NamedDeck *arg0, int arg1);

extern NamedDeck data_02095c88;
/* Its definition ignores the argument that is passed here. */
extern void func_ov011_0227b0c8(int arg0);
extern void func_ov000_021bb804(void);
extern void func_ov000_021bb6b0(void);
extern void func_ov000_021bbc78(int mode, int index, int arg2);
extern void func_ov000_021b96bc(int index);
extern void func_ov011_02275304(void);
extern void func_ov011_0227a340(u8 *param);
extern void func_ov011_0227a370(void);

int func_ov011_0227fd00(u32 index) {
    Ov011_0227da00 *ptr = &data_ov011_02292660;

    switch (index) {
    case 0:
        ptr->unkc00_17 = 1;
        func_ov011_0227b0c8(1);
        break;
    case 1:
        ptr->unkc00_17 = 2;
        func_ov011_0227b0c8(1);
        break;
    case 2:
        ptr->unkc00_17 = 3;
        func_ov011_0227b0c8(1);
        break;
    case 3:
        func_ov000_021bb804();
        func_ov000_021bb6b0();
        func_ov000_021bb234(&data_02095c88, 1);
        func_ov000_021bbc78(1, 0, 0);
        func_ov000_021bbc78(7, 1, 0);
        func_ov000_021bbc78(7, 2, 0);
        func_ov000_021b96bc(1);
        func_ov000_021b96bc(2);
        func_ov011_02275304();
        func_ov011_0227a340((u8 *)&data_02095c88);
        func_ov011_0227a370();
        break;
    case 4:
        func_ov000_021bb804();
        func_ov000_021bb6b0();
        func_ov000_021bbc78(1, 0, 0);
        func_ov000_021bbc78(7, 1, 0);
        func_ov000_021bbc78(7, 2, 0);
        func_ov011_02275304();
        break;
    }
    return 1;
}
