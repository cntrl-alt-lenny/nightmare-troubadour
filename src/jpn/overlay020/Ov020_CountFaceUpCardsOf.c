#include "../game/ov020_field_counts.h"

/* Ov020_CountFaceUpCardsOf: thunk — tail-call Ov020_CountFaceUpCardsOfExcept with r2=~0x0.
 *
 *     ldr ip, =
 *     mvn r2, #0x0
 *     bx  ip
 */

int Ov020_CountFaceUpCardsOf(int player, int id) {
    return Ov020_CountFaceUpCardsOfExcept(player, id, -1);
}
