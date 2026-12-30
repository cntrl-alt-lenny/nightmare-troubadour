#include "game/ov010_shared.h"

extern char data_ov010_021bfc3c[];
extern char data_ov010_021c0844[];
extern Ov010_021bf204 data_ov010_021c0870;
extern int func_ov010_021be5f8(Ov010_021bbeb0 *handle);
extern int func_ov010_021bebe4(void **handle);
extern int func_ov010_021bf7c0(Ov010_021bf204 *handle);
extern int func_0201f2cc(void);
extern void func_02026ad0(void);
extern void func_02026f24(void);
extern void func_02027bd4(void);
extern void func_02005be4(void);
extern void func_020074b8(void);

int func_ov010_021bb490(void) {
    func_ov010_021be5f8((Ov010_021bbeb0 *)data_ov010_021bfc3c);
    func_ov010_021bebe4((void **)data_ov010_021c0844);
    func_ov010_021bf7c0((Ov010_021bf204 *)&data_ov010_021c0870);
    func_0201f2cc();
    func_02026ad0();
    func_02026f24();
    func_02027bd4();
    func_02005be4();
    func_020074b8();
    return 1;
}
