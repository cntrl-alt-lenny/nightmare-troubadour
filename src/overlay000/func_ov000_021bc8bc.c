#include "game/ov000_shared.h"

extern Ov000_021bb7a0 *func_ov000_021bc934(int id);

u32 func_ov000_021bc8bc(int id, int index) {
    return func_ov000_021bc934(id)[index].unk0_19;
}
