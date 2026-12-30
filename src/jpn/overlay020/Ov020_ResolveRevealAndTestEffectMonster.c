#include "../game/ov020_chain_state.h"
#include "../game/ov020_player.h"

extern void func_ov020_021d3c04(int player, int slot, int faceUp);
extern void func_ov020_021db884(int player, u16 card);
extern void Ov020_QueueWait(int threshold);
extern int Card_IsEffectMonster(int id);
extern int Ov020_TryDestroyFirstTarget(Ov020Effect *effect);

int Ov020_ResolveRevealAndTestEffectMonster(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int target = Ov020_GetTargetSlot(effect, 0);
    int player = target & 0xff;
    int slot = ((u16)target >> 8) & 0xff;
    u16 card = Ov020_GetSlot(player, slot)->card.id;

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_IsTargetStillThere(effect, 0, 0) != 0 &&
                Ov020_GetSlot(player, slot)->faceUp == 0 &&
                Ov020_GetSlot(player, slot)->battlePosition != 0) {
            func_ov020_021d3c04(player, slot, 1);
            return 0x7f;
        }
        return 0;
    case 0x7f:
        func_ov020_021db884(player, card);
        Ov020_QueueWait(0x1e);
        return 0x7e;
    case 0x7e:
        if (Card_IsEffectMonster(card) != 0) {
            if (Ov020_TryDestroyFirstTarget(effect) != 0) {
                return 0;
            }
        }
        func_ov020_021d3c04(player, slot, 0);
        return 0;
    }
    return 0;
}
