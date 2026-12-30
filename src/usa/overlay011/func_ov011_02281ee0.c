#include "../game/ov011_shared.h"
#include "../game/ov000_shared.h"

extern NamedDeck data_02095ce8;
/* Its definition ignores the argument that is passed here. */
extern void func_ov011_0227d2a8(int arg0);
extern void func_ov000_021bb900(void);
extern void func_ov000_021bb7ac(void);
extern void func_ov000_021bbd74(int mode, int index, int arg2);
extern void func_ov000_021b97bc(int index);
extern void func_ov011_022774e4(void);
extern void func_ov011_0227c520(u8 *param);
extern void func_ov011_0227c550(void);

int func_ov011_02281ee0(u32 index) {
    Ov011_0227da00 *ptr = &data_ov011_02294840;

    switch (index) {
    case 0:
        ptr->unkc00_17 = 1;
        func_ov011_0227d2a8(1);
        break;
    case 1:
        ptr->unkc00_17 = 2;
        func_ov011_0227d2a8(1);
        break;
    case 2:
        ptr->unkc00_17 = 3;
        func_ov011_0227d2a8(1);
        break;
    case 3:
        func_ov000_021bb900();
        func_ov000_021bb7ac();
        func_ov000_021bb334(&data_02095ce8, 1);
        func_ov000_021bbd74(1, 0, 0);
        func_ov000_021bbd74(7, 1, 0);
        func_ov000_021bbd74(7, 2, 0);
        func_ov000_021b97bc(1);
        func_ov000_021b97bc(2);
        func_ov011_022774e4();
        func_ov011_0227c520((u8 *)&data_02095ce8);
        func_ov011_0227c550();
        break;
    case 4:
        func_ov000_021bb900();
        func_ov000_021bb7ac();
        func_ov000_021bbd74(1, 0, 0);
        func_ov000_021bbd74(7, 1, 0);
        func_ov000_021bbd74(7, 2, 0);
        func_ov011_022774e4();
        break;
    }
    return 1;
}
