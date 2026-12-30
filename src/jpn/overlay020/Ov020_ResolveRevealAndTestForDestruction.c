#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern u32 Card_GetType(int id);
extern int Ov020_TryDestroySlot(Ov020Effect *effect, int player, int slot);
extern void func_ov020_021d3c04(int player, int slot, int faceUp);
extern void func_ov020_021db884(int player, u16 card);
extern void Ov020_QueueWait(int threshold);

int Ov020_ResolveRevealAndTestForDestruction(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int target;
    int wanted = 1;

    if (effect->id == 0x117b || effect->id == 0x12eb) {
        wanted = 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, &target) != 0) {
        int player = target & 0xff;
        int slot = ((u16)target >> 8) & 0xff;
        int card = Ov020_GetSlot(player, slot)->card.id;

        if (card != 0) {
            if (Ov020_GetSlot(player, slot)->faceUp != 0) {
                if (wanted == (Card_GetType(card) == 0x17)) {
                    Ov020_TryDestroySlot(effect, player, slot);
                }
                return 0;
            }
            func_ov020_021d3c04(player, slot, 1);
            func_ov020_021db884(player, card);
            Ov020_QueueWait(30);
            if (wanted == (Card_GetType(card) == 0x17)) {
                if (Ov020_TryDestroySlot(effect, player, slot) != 0) {
                    return 0;
                }
            }
            func_ov020_021d3c04(player, slot, 0);
        }
    }
    return 0;
}
