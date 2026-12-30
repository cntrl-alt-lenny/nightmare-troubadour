#include "../game/ov020_status.h"
#include "../game/ov020_view.h"

extern void func_ov020_0226bdbc(Ov020DuelStatus *status, int phase);

void func_ov020_0226bc1c(Ov020DuelStatus *status, int player, int phase) {
    int previous = status->turnPlayer;

    if (previous != player) {
        int first = (previous < 0) ? 1 : 0;

        status->playerScale = 0x100 - (first << 7);
        status->turnPlayer = player;
        status->phase = 7;
    }
    if (status->phase == phase) {
        return;
    }
    status->phase = phase;
    func_ov020_0226bdbc(status, status->phase);
}
