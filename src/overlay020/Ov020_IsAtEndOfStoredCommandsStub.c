#include "game/ov020_command.h"

/* Ov020_IsAtEndOfStoredCommandsStub: const-return — `return 1`.
 *
 *     mov r0, #0x1
 *     bx  lr
 */

int Ov020_IsAtEndOfStoredCommandsStub(void) { return 1; }
