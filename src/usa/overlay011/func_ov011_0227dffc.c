#include "../game/ov011_shared.h"
#include "../game/ov000_object.h"

extern Ov000Object data_ov011_02293f0c[];
extern int func_ov011_0227f044(void);
extern void func_ov011_0227e4bc(void);
extern void func_ov011_022810cc(Ov011_0226a278 *);
extern void func_ov011_0227fa24(void);

void func_ov011_0227dffc(void) {
    data_ov011_02293508.unkd74_5 = 0;
    data_ov011_02293508.unkd74_9 = 0;
    data_ov011_02294508.unk330_0 = 5;
    data_ov011_02294508.unk330_18 = func_ov011_0227f044();
    data_ov011_02294508.unk330_23 = 0;
    func_ov011_0227e4bc();
    func_ov011_022810cc((Ov011_0226a278 *)data_ov011_02293f0c);
    func_ov011_0227fa24();
}
