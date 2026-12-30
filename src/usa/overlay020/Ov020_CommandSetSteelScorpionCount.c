#include "../game/ov020_command.h"
#include "../game/ov020_player.h"

extern int func_ov020_021bb984(int player, int slot);
extern void func_ov020_021bb56c(int player, int slot, int effectId, int removeAll);
extern void func_ov020_021bb6c0(int player, int slot, int kindAndParameter, int pair, int value);
extern int func_ov020_02255320(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);

void Ov020_CommandSetSteelScorpionCount(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int slot = gOv020_CommandQueue.current.a;
    int previous = func_ov020_021bb984(player, slot);
    int count = (previous == 0 || previous > gOv020_CommandQueue.current.b) ? gOv020_CommandQueue.current.b : previous;

    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        gOv020_CommandQueue.active = 0;
        return;
    }
    switch (gOv020_CommandQueue.step) {
    case 0:
        func_ov020_021bb56c(player, slot, 0x1130, 1);
        func_ov020_021bb6c0(player, slot, 3, 0x1130, count);
        func_ov020_02255320(0x26, player, slot, count);
        gOv020_CommandQueue.step++;
        return;
    case 1:
        if (Ov020_IsScreenCommandBusy(0x26) == 0) {
            gOv020_CommandQueue.active = 0;
        }
        return;
    }
}
