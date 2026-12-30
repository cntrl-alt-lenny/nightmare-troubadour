#include "game/ov020_command.h"
#include "game/ov020_shared.h"

extern int Ov020_IsScreenCommandBusy(int kind);

void func_ov020_021d0140(void) {
    if (Ov020_IsScreenCommandBusy(5) == 0) {
        gOv020_CommandQueue.active = 0;
    }
}
