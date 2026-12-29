/* Ov020_GetStoredCommandStub: const-return — `return 0`.
 *
 *     mov r0, #0x0
 *     bx  lr
 */

#include "game/ov020_command.h"

Ov020Command *Ov020_GetStoredCommandStub(void) { return 0; }
