#include "../game/ov020_chain_state.h"
#include "../game/ov020_player.h"

extern void func_ov020_021dba4c(int player, u16 card);
extern void Ov020_QueueWait(int threshold);
extern u32 Card_GetType(int id);
extern int Ov020_CanPlaySetSlotById(int player, int slot, int id);
extern void func_ov020_021dbb4c(int player, u16 a, int b);
extern void func_ov020_021dded0(u32 packed, int copy);
extern int Ov020_TryDestroySlot(Ov020Effect *effect, int player, int slot);
extern int Ov020_ReturnSlotToDeck(Ov020Effect *effect, int player, int slot);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveBaitDoll(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int player, slot;
    int id;
    int owner;
    int target;

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_IsTargetStillThere(effect, 0, 0)) {
            target = Ov020_GetTargetSlot(effect, 0);
            player = (u8)target;
            slot = (u8)((u16)target >> 8);
            id = Ov020_GetSlot(player, slot)->card.id;
            if (id != 0 && Ov020_GetSlot(player, slot)->faceUp == 0) {
                Ov020_FlipCardByEffect(effect, player, slot, 0);
                func_ov020_021dba4c(player, id);
                Ov020_QueueWait(0x1e);
                if (Card_GetType(id) == 0x17 && effect->trapsProtected == 0) {
                    if (Ov020_CanPlaySetSlotById(player, slot, id)) {
                        func_ov020_021dbb4c(player, id, slot);
                        func_ov020_021dded0((((unsigned int)player << 31) & 0x80000000)
                                        | ((slot << 16) & 0x1f0000) | (id & 0xffff),
                                (u16)(Ov020_GetSlot(player, slot)->card.player
                                        + Ov020_GetSlot(player, slot)->card.index * 2));
                    } else {
                        return 0x7f;
                    }
                } else {
                    Ov020_FlipCardByEffect(effect, player, slot, 0);
                }
            }
        }
        return 0x64;
    case 0x7f:
        target = Ov020_GetTargetSlot(effect, 0);
        Ov020_TryDestroySlot(effect, (u8)target, (u8)((u16)target >> 8));
        return 0x64;
    case 0x64:
        if (Ov020_GetSlot(effect->player, effect->slot)->card.id != 0) {
            owner = Ov020_GetSlot(effect->player, effect->slot)->card.player;
            Ov020_ReturnSlotToDeck(effect, effect->player, effect->slot);
            Ov020_QueueDeckShuffle(owner);
        }
        return 0;
    default:
        return 0;
    }
}
