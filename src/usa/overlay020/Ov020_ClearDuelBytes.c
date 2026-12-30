#include <runtime/string.h>
#include "../game/ov020_duel.h"

void Ov020_ClearDuelBytes(void *dst, int size) {
    memset(dst, 0, size);
}
