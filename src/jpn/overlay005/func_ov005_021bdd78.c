#include "../game/script_player.h"
#include "../game/ov003_shared.h"
#include "../game/ov005_shared.h"

extern int func_ov005_021bd9ac(Ov005_021c0ef4 *arg0, int arg1);
extern int func_ov003_021b5bcc(Ov003_021bb224 *);

int func_ov005_021bdd78(Ov005_021c0ef4 *arg0) {
    if (arg0->script) {
        func_0201edcc(arg0->script);
        arg0->script = 0;
    }
    func_ov005_021bd9ac(arg0, 0);
    if (arg0->unk14) {
        func_ov003_021b57fc(&data_ov003_021b8fa4, 0);
        func_ov003_021b5bcc(&data_ov003_021b8fa4);
    }
    return 1;
}
