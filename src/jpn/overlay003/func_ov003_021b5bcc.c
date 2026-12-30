#include "../game/script_player.h"
#include "../game/ov003_shared.h"

int func_ov003_021b5bcc(Ov003_021bb224 *arg0) {
    if (arg0->unk0 != 0) {
        func_0201edcc(arg0->unk0);
        arg0->unk0 = 0;
    }
    if (arg0->unk4 != 0) {
        func_0201edcc(arg0->unk4);
        arg0->unk4 = 0;
    }
    return 1;
}
