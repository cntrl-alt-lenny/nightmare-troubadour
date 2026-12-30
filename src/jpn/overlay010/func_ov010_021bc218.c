#include "../game/script_player.h"
#include "../game/ov010_shared.h"
#include "../game/ov003_shared.h"

extern int func_ov010_021ba190(Ov010_021bbeb0 *arg0, int arg1);
extern int func_ov003_021b6d48(void *unused);

int func_ov010_021bc218(Ov010_021bbeb0 *arg0) {
    if (arg0->script != 0) {
        func_0201edcc(arg0->script);
        arg0->script = 0;
    }
    if (arg0->unk4 != 0) {
        func_0201edcc(arg0->unk4);
        arg0->unk4 = 0;
    }
    func_ov010_021ba190(arg0, 0);
    func_ov003_021b6d48(&data_ov003_021b90f8);
    return 1;
}
