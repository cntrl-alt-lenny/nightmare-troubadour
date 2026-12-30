#include "game/ov005_shared.h"

extern Ov005_021c087c data_ov005_021c087c;
extern Ov005_021c0a94 data_ov005_021c0a94;
extern char data_ov005_021c0b60[];
extern Ov005_021c0ef4 data_ov005_021c0ef4;
extern int func_ov005_021bdefc(void **handle);
extern int func_ov005_021bf160(Ov005_021c0a94 *self);
extern int func_ov005_021bf824(void **handle);
extern int func_ov005_021c00a4(Ov005_021c0ef4 *handle);
extern int func_0201f2cc(void);
extern void func_02026ad0(void);
extern void func_02026f24(void);
extern void func_02027bd4(void);
extern void func_02005be4(void);
extern void func_020074b8(void);

int func_ov005_021bb4a4(void) {
    func_ov005_021bdefc((void **)&data_ov005_021c087c);
    func_ov005_021bf160(&data_ov005_021c0a94);
    func_ov005_021bf824((void **)data_ov005_021c0b60);
    func_ov005_021c00a4((Ov005_021c0ef4 *)&data_ov005_021c0ef4);
    func_0201f2cc();
    func_02026ad0();
    func_02026f24();
    func_02027bd4();
    func_02005be4();
    func_020074b8();
    return 1;
}
