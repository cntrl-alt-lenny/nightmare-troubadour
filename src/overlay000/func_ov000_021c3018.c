#include "game/main_shared.h"

extern Main_020192dc *func_020192dc(void);

int func_ov000_021c3018(int *args) {
    func_020192dc()->unk18_2 = args[1];
    func_020192dc()->unk18_7 = args[2];
    return 1;
}
