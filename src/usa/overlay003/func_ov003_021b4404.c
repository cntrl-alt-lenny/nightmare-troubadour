#include "../game/ov003_shared.h"

extern char data_ov003_021b8670[];

extern int func_ov003_021b4e90(void **handle);
extern int func_ov003_021b5d78(Ov003_021bb224 *);
extern int func_0201f124(void);
extern void func_02027a2c(void);
extern void func_02005b0c(void);
extern void func_020073dc(void);

int func_ov003_021b4404(void) {
    func_ov003_021b4e90((void **)data_ov003_021b8670);
    func_ov003_021b5970((Ov003_021bb224 *)&data_ov003_021b9184, 0);
    func_ov003_021b5d78((Ov003_021bb224 *)&data_ov003_021b9184);
    func_0201f124();
    func_02027a2c();
    func_02005b0c();
    func_020073dc();
    return 1;
}
