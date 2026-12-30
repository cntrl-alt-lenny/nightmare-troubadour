#include "../game/ov020_command.h"
#include "../game/ov020_player.h"

extern const int data_ov020_022743a8[];
extern int func_ov020_02255320(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);

void Ov020_CommandShowDestinyBoardWin(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int slot;
    int i;

    if (gOv020_CommandQueue.step == 0) {
        for (i = 0; i < 5; i++) {
            for (slot = 5; slot < 10; slot++) {
                if (data_ov020_022743a8[i] == Ov020_GetSlot(player, slot)->card.id) {
                    func_ov020_02255320(0x3b, player, slot, (u16)((i & 0xff) | 0x100));
                    break;
                }
            }
        }
        gOv020_CommandQueue.step++;
    } else {
        if (Ov020_IsScreenCommandBusy(0x3b) == 0) {
            gOv020_CommandQueue.active = 0;
        }
    }
}
