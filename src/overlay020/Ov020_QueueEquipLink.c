#include "game/ov020_queue.h"

/* Ov020_QueueEquipLink: thunk — tail-call Ov020_QueueLinkSlots with r3=0xa.
 *
 *     ldr ip, =
 *     mov r3, #0xa
 *     bx  ip
 */

/* The u16 parameters in the definition add narrowing instructions here. */
extern void Ov020_QueueLinkSlots(int player, int packedSource, int packedTarget, int kind);

void Ov020_QueueEquipLink(int player, int packedSource, int packedTarget) {
    Ov020_QueueLinkSlots(player, packedSource, packedTarget, 0xa);
}
