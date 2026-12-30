#include "game/ov020_chain_state.h"
#include "game/ov020_player.h"

extern int Ov020_RemoveSlotFromPlay(Ov020Effect *effect, int player, int slot, int flags);
extern int Card_IsToken(int id);
extern int func_ov020_021c06bc(int player, int slot, int a);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern u32 Ov020_FindCard(u32 copy);
extern int Ov020_FindFreeMonsterZone(int player);
extern void func_ov020_021d483c(int player, int copy);
extern void Ov020_QueueMoveCopyToSlot(int sourcePlayer, int area, int copy, int targetPlayer, int slot,
        int faceUp, int battlePosition);
extern int Card_IsMonster(int id);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);
extern void Ov020_QueueSetSlotFlag(int player, int slot, int bit, int enabled);

int Ov020_ResolveTemporarilyRemoveMonster(Ov020Effect *effect) {
    if (effect->category == 0) {
        if (Ov020_IsTargetStillThere(effect, 0, 0) != 0) {
            int target = Ov020_GetTargetSlot(effect, 0);
            int player = (u8)target;
            int slot = (u8)((u16)target >> 8);

            if (Ov020_EffectStillFitsSlot(effect, player, slot) != 0) {
                int removed = Ov020_GetSlot(player, slot)->card.player +
                        Ov020_GetSlot(player, slot)->card.index * 2;

                if (Ov020_RemoveSlotFromPlay(effect, player, slot, 0) == 0) {
                    return 0;
                }
                if (Card_IsToken(Ov020_GetSlot(player, slot)->card.id) == 0) {
                    int position = Ov020_GetSlot(player, slot)->battlePosition;
                    int controller = func_ov020_021c06bc(player, slot, 1);

                    Ov020_QueueAddPlayerEffect(effect->player, effect->id, 1,
                            (u16)((u8)removed | ((u8)(position + controller * 2) << 8)));
                }
            }
        }
        return 0;
    }
    if (effect->choiceCount == 2) {
        int copy = effect->targets[0];
        int position = effect->targets[1] & 1;
        int controller = effect->targets[1] >> 1;
        int location = Ov020_FindCard(copy);
        int id = Ov020_GetCopyCardId(copy);

        switch (gOv020_Chain.resolveResult) {
        case 0x80: {
            int removedPlayer = (u8)location;
            int freeSlot = Ov020_FindFreeMonsterZone(effect->player);
            int area = (u8)((u16)location >> 8);

            gOv020_Chain.resolveValue = freeSlot;
            if (area != 0xf) {
                return 0;
            }
            if (freeSlot < 0) {
                func_ov020_021d483c(removedPlayer, copy);
                return 0;
            }
            Ov020_QueueMoveCopyToSlot(removedPlayer, 0xf, copy, effect->player, freeSlot, 1, position);
            return 0x7f;
        }
        case 0x7f:
            if (Card_IsMonster(id) == 0) {
                Ov020_DestroySlotBySourceId(effect->player, gOv020_Chain.resolveValue, 0,
                        effect->id);
            } else if (effect->player != controller) {
                Ov020_QueueSetSlotFlag(effect->player, gOv020_Chain.resolveValue, 0,
                        !(Ov020_GetSlot(effect->player, gOv020_Chain.resolveValue)->flags & 1));
            }
            return 0;
        }
    }
    return 0;
}
