#include "game/ov010_shared.h"

extern int func_0201efbc(void *ptr);
extern int func_ov010_021bf204(Ov010_021bf204 *self, int show);
extern int func_ov003_021b7a10(void *self, int show);
extern int func_ov003_021b7e18(void *arg0);
extern char data_ov003_021bb224[];

int func_ov010_021bf7c0(Ov010_021bf204 *arg0) {
    if (arg0->script) {
        func_0201efbc(arg0->script);
        arg0->script = 0;
    }
    func_ov010_021bf204(arg0, 0);
    if (arg0->unk10) {
        func_ov003_021b7a10(data_ov003_021bb224, 0);
        func_ov003_021b7e18(data_ov003_021bb224);
    }
    return 1;
}
