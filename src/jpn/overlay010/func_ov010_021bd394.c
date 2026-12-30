#include "../game/script_player.h"
#include "../game/ov010_shared.h"
#include "../game/ov003_shared.h"

extern int func_ov010_021bcdd8(Ov010_021bf204 *self, int show);
extern int func_ov003_021b5bcc(Ov003_021bb224 *arg0);

int func_ov010_021bd394(Ov010_021bf204 *arg0) {
    if (arg0->script) {
        func_0201edcc(arg0->script);
        arg0->script = 0;
    }
    func_ov010_021bcdd8(arg0, 0);
    if (arg0->unk10) {
        func_ov003_021b57fc((Ov003_021bb224 *)&data_ov003_021b8fa4, 0);
        func_ov003_021b5bcc((Ov003_021bb224 *)&data_ov003_021b8fa4);
    }
    return 1;
}
