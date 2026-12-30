#include "game/ov010_shared.h"
#include "game/ov003_shared.h"

extern Ov003_021b8e4c data_ov003_021bb378;

extern int func_0201efbc(void *ptr);
extern int func_ov010_021bc54c(Ov010_021bbeb0 *arg0, int arg1);
extern int func_ov003_021b8f94(void *unused);

int func_ov010_021be5f8(Ov010_021bbeb0 *arg0) {
    if (arg0->script != 0) {
        func_0201efbc(arg0->script);
        arg0->script = 0;
    }
    if (arg0->unk4 != 0) {
        func_0201efbc(arg0->unk4);
        arg0->unk4 = 0;
    }
    func_ov010_021bc54c(arg0, 0);
    func_ov003_021b8f94(&data_ov003_021bb378);
    return 1;
}
