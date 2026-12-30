#include "../game/ov000_shared.h"

extern int func_02007bf4(int index, int bit);

int func_ov000_021c1114(Ov000_021c36e8 *entry) {
    return func_02007bf4(1, entry->unk4 - 1) != 0;
}
