#include "../game/ov020_player.h"
#include "../game/ov020_request_values.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov020_IsUnaffectedBySpell(int a, int b, int c);

int func_ov020_02239da4(int player, int area, int index) {
    int slot = area + index;

    if (slot > 4) {
        return 0;
    }
    if (Ov020_CanTribute(data_ov020_0227f9cc.turnPlayer, player, slot) == 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return 0;
    }
    return Ov020_IsUnaffectedBySpell(player, slot, player != data_ov020_022803cc.requestValues[1]) ? 0 : 0x800;
}
