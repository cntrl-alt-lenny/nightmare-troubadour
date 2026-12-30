#include "game/ov003_shared.h"
#include "game/ov005_shared.h"

extern int func_0201efbc(void *ptr);
extern int func_ov005_021bfcd8(Ov005_021c0ef4 *arg0, int arg1);
extern int func_ov003_021b7a10(Ov003_021bb224 *, int);
extern int func_ov003_021b7e18(Ov003_021bb224 *);

extern Ov003_021bb224 data_ov003_021bb224;

int func_ov005_021c00a4(Ov005_021c0ef4 *arg0) {
    if (arg0->script) {
        func_0201efbc(arg0->script);
        arg0->script = 0;
    }
    func_ov005_021bfcd8(arg0, 0);
    if (arg0->unk14) {
        func_ov003_021b7a10(&data_ov003_021bb224, 0);
        func_ov003_021b7e18(&data_ov003_021bb224);
    }
    return 1;
}
