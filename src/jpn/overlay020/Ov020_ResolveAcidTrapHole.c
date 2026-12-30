#include "../game/ov020_chain_state.h"
#include "../game/ov020_player.h"

extern void func_ov020_021db984(int player, u16 a, int b);
extern int func_ov020_02229360(Ov020Effect *effect, Ov020Effect *previous);
extern int func_ov020_022292d4(Ov020Effect *effect, Ov020Effect *previous);
extern int func_ov020_02229248(Ov020Effect *effect, Ov020Effect *previous);
extern void func_ov020_021db884(int player, u16 card);
extern void Ov020_QueueWait(int threshold);
extern void func_ov020_02228c84(int standbyPlayer, int skip);
extern int Ov020_GetSlotDefense(int player, int slot);
extern int Ov020_TryDestroySlot(Ov020Effect *effect, int player, int slot);

int Ov020_ResolveAcidTrapHole(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int target;
    int player;
    int slot;
    int id;

    if (effect->effectNegated) {
        return 0;
    }
    target = Ov020_GetTargetSlot(effect, 0);
    player = (u8)target;
    slot = (u8)((u16)target >> 8);
    id = Ov020_GetSlot(player, slot)->card.id;
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_IsTargetStillThere(effect, 0, 0) != 0
                && Ov020_GetSlot(player, slot)->battlePosition != 0
                && Ov020_GetSlot(player, slot)->faceUp == 0) {
            if (id == 0x1174 || id == 0x133b) {
                Ov020_FlipCardByEffect(effect, player, slot, 0);
                {
                    SlotDepartureEvent state = {0};
                    Ov020Effect flipped = {0};

                    state.copy = Ov020_GetSlot(player, slot)->card.player
                            + Ov020_GetSlot(player, slot)->card.index * 2;
                    state.controller = player;
                    state.slot = slot;
                    state.battlePosition = Ov020_GetSlot(player, slot)->battlePosition;
                    state.countsAsDestroyed = Ov020_GetSlot(player, slot)->faceUp;
                    flipped.id = id;
                    flipped.player = player;
                    flipped.slot = slot;
                    flipped.copy = Ov020_GetSlot(player, slot)->card.player
                            + Ov020_GetSlot(player, slot)->card.index * 2;
                    flipped.category = 1;
                    flipped.departure = state;
                    func_ov020_021db984(player, id, slot);
                    func_ov020_02229360(&flipped, 0);
                    func_ov020_022292d4(&flipped, 0);
                    func_ov020_02229248(&flipped, 0);
                }
            } else {
                Ov020_FlipCardByEffect(effect, player, slot, 1);
            }
            return 0x7f;
        }
        return 0;
    case 0x7f:
        func_ov020_021db884(player, id);
        Ov020_QueueWait(0x1e);
        func_ov020_02228c84(-1, 0);
        return 0x7e;
    case 0x7e:
        if (Ov020_GetSlotDefense(player, slot) > 2000) {
            Ov020_FlipCardByEffect(effect, player, slot, 0);
        } else {
            Ov020_TryDestroySlot(effect, player, slot);
        }
        return 1;
    }
    return 0;
}
