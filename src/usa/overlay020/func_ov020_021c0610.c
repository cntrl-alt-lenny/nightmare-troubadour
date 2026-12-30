#include "../game/ov020_player.h"

extern int func_ov020_021c06ec(int player, int slot);
extern int func_ov020_021c7e30(int player);
extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_HasFaceUpToonWorld(int arg);
extern int Card_IsToon(int id);
extern int Card_IsSpecialSummonOnly(int card);

int func_ov020_021c0610(int player, int slot) {
    if (Ov020_GetSlot(player, slot)->faceUp != 0) {
        return 0;
    }
    if (func_ov020_021c06ec(player, slot) == 0) {
        return 0;
    }
    if (func_ov020_021c7e30(player) == 0) {
        return 0;
    }
    if (Ov020_CanSpecialSummon(player) == 0 || Ov020_HasFaceUpToonWorld(player) == 0) {
        int id = Ov020_GetSlot(player, slot)->card.id;

        if (Card_IsToon(id) != 0 && Card_IsSpecialSummonOnly(id) != 0) {
            return 0;
        }
    }
    return 1;
}
