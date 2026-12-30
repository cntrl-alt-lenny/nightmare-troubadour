#include "../game/ov020_request.h"

typedef unsigned short u16;

void func_ov020_02236b34(int player, int effectId, const u16 *cards, int count) {
    u16 values[8];
    int i;

    values[0] = (u16)effectId;
    for (i = 0; i < count; i++) {
        values[i + 1] = cards[i];
    }
    Ov020_StartPlayerRequestWithValues(player, 0xc, values, count + 1);
}
