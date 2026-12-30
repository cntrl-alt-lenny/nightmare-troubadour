#include "game/types.h"
#include "../game/ov020_request.h"

/* Zero asks for a random index. A nonzero count removes that many cards if available. */
void Ov020_RequestRandomHandIndexOrRemoval(int player, int removeCount) {
    Ov020_StartPlayerRequest(player, 4, 0, (u16)removeCount);
}
