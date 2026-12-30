#include "../game/script_player.h"
#include "../game/ov010_shared.h"
#include "../game/ov003_shared.h"

extern int func_ov010_021ba3a0(Ov010_021bbeb0 *arg0, int arg1);
extern int func_ov003_021b6ef4(void *unused);

int func_ov010_021bc428(Ov010_021bbeb0 *arg0) {
    if (arg0->script != 0) {
        func_0201ee14(arg0->script);
        arg0->script = 0;
    }
    if (arg0->unk4 != 0) {
        func_0201ee14(arg0->unk4);
        arg0->unk4 = 0;
    }
    func_ov010_021ba3a0(arg0, 0);
    func_ov003_021b6ef4(&data_ov003_021b92d8);
    return 1;
}
