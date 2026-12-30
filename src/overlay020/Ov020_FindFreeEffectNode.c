#include "game/ov020_field.h"
#include "game/ov020_effects.h"

int Ov020_FindFreeEffectNode(int unused) {
    int index = 1;

    if (DUEL.nodes[1].kind == 0) {
        return 1;
    }
    do {
        ++index;
    } while (DUEL.nodes[index].kind != 0);
    return index;
}
