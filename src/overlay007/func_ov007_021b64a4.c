#include "game/ov007_shared.h"
#include "game/save.h"

extern int func_ov007_021b6cf4(Ov007_021b8e90 *arg0);
extern int func_ov007_021b7c38(Ov007_021b8ecc *arg0);
extern int func_0201f2cc(void);
extern void func_02026f24(void);
extern void func_02027bd4(void);
extern void func_02005be4(void);
extern void func_020074b8(void);

int func_ov007_021b64a4(void) {
    gSave.titles[0] += data_ov007_021b8ecc.unk18;
    func_ov007_021b6cf4(&data_ov007_021b8e90);
    func_ov007_021b7c38(&data_ov007_021b8ecc);
    func_0201f2cc();
    func_02026f24();
    func_02027bd4();
    func_02005be4();
    func_020074b8();
    return 1;
}
