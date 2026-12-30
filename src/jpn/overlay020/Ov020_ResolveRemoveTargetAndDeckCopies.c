#include "../game/ov020_chain_state.h"
#include "../game/ov020_player.h"

extern void func_ov020_021db884(int player, u16 cardId);
extern int Ov020_RemoveSlotFromPlay(Ov020Effect *effect, int player, int slot, int flags);
extern void Ov020_QueueWait(int threshold);
extern int Card_IsMonster(int id);
extern int Card_GetFlipKind(int id);
extern u32 Card_GetType(int id);
extern void func_ov020_021d98c4(int player, int cardId, int all, int opposing);
extern void Ov020_RequestShowOtherDeck(int player);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveRemoveTargetAndDeckCopies(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int packed;
    int id, side, slot;

    if (effect->effectNegated) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_IsTargetStillThere(effect, 0, &packed) == 0) {
            return 0;
        }
        side = (u8)packed;
        slot = (u8)((u16)packed >> 8);
        if (Ov020_GetSlot(side, slot)->card.id == 0) {
            return 0;
        }
        if (Ov020_GetSlot(side, slot)->faceUp != 0) {
            return 0;
        }
        effect->targets[1] = Ov020_GetSlot(side, slot)->card.id;
        id = effect->targets[1];
        func_ov020_021db884(side, id);
        if (Ov020_RemoveSlotFromPlay(effect, side, slot, 2) == 0) {
            return 0;
        }
        Ov020_QueueWait(30);
        switch (effect->id) {
        case 0x1363:
            if (Card_IsMonster(id) != 0) {
                if (Card_GetFlipKind(id) == 1) {
                    return 0x7f;
                }
            }
            return 0;
        case 0x1364:
            return Card_GetType(id) == 0x17 ? 0x7f : 0;
        }
        return 0;
    case 0x7f:
        func_ov020_021d98c4(effect->player, effect->targets[1], 1, 0);
        return 0x7e;
    case 0x7e:
        func_ov020_021d98c4(1 - effect->player, effect->targets[1], 1, 1);
        return 0x7d;
    case 0x7d:
        Ov020_RequestShowOtherDeck(effect->player);
        return 0x7c;
    case 0x7c:
        Ov020_RequestShowOtherDeck(1 - effect->player);
        return 0x7b;
    case 0x7b:
        Ov020_QueueDeckShuffle(effect->player);
        return 0x7a;
    case 0x7a:
        Ov020_QueueDeckShuffle(1 - effect->player);
        return 1;
    }
    return 0;
}
