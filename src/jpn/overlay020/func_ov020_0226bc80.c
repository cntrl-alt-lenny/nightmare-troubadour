#include "../game/ov020_status.h"

extern void func_ov020_0226bfd4(Ov020DuelStatus *status, int player, int face);

void func_ov020_0226bc80(Ov020DuelStatus *status, int player, int face) {
    if (face != status->faces[player]) {
        func_ov020_0226bfd4(status, player, face);
    }
    status->faceTicks[player] = 0x3c;
}
