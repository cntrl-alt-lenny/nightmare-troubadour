#include "../game/script_player.h"
#include "../game/ov003_shared.h"
#include "../game/ov005_shared.h"

extern int func_ov005_021bdb8c(Ov005_021c0ef4 *arg0, int arg1);
extern int func_ov003_021b5d78(Ov003_021bb224 *);

int func_ov005_021bdf58(Ov005_021c0ef4 *arg0) {
    if (arg0->script) {
        func_0201ee14(arg0->script);
        arg0->script = 0;
    }
    func_ov005_021bdb8c(arg0, 0);
    if (arg0->unk14) {
        func_ov003_021b5970(&data_ov003_021b9184, 0);
        func_ov003_021b5d78(&data_ov003_021b9184);
    }
    return 1;
}
