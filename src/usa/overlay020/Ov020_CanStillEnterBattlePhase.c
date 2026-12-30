#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int func_ov020_021c250c(int player, int cardId);
extern int Ov020_CountInGraveByType(int player, int a);

int Ov020_CanStillEnterBattlePhase(int player) {
    if (data_ov020_0227fc6c.turnCount == 0) {
        return 0;
    }
    if (data_ov020_0227fc6c.phase > 3) {
        return 0;
    }
    if ((Ov020_GetSlot(player, 0xb)->flags >> 18) & 1) {
        return 0;
    }
    if (Ov020_SlotHasEffect(player, 0xb, 0x15f0) != 0) {
        return 0;
    }
    if (func_ov020_021c250c(0, 0x16d4) != 0 && Ov020_CountInGraveByType(0, 0x16) == 0) {
        return 0;
    }
    if (func_ov020_021c250c(1, 0x16d4) != 0 && Ov020_CountInGraveByType(1, 0x16) == 0) {
        return 0;
    }
    return 1;
}
