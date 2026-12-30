#include "game/ov011_shared.h"
#include "game/ov000_object.h"

extern Ov011_0227c6c8 data_ov011_0227c6c8;
extern Ov011_0227d6c8 data_ov011_0227d6c8;
extern Ov000Object data_ov011_0227d0cc[];
extern int func_ov011_02268128(void);
extern void func_ov011_022674cc(void);
extern void func_ov011_0226a278(Ov011_0226a278 *);
extern void func_ov011_02268bd0(void);

void func_ov011_0226700c(void) {
    data_ov011_0227c6c8.unkd74_5 = 0;
    data_ov011_0227c6c8.unkd74_9 = 0;
    data_ov011_0227d6c8.unk330_0 = 5;
    data_ov011_0227d6c8.unk330_18 = func_ov011_02268128();
    data_ov011_0227d6c8.unk330_23 = 0;
    func_ov011_022674cc();
    func_ov011_0226a278((Ov011_0226a278 *)data_ov011_0227d0cc);
    func_ov011_02268bd0();
}
