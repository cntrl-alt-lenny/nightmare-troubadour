#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern u32 Card_GetType(int id);
extern void func_ov020_021d3c04(int player, int slot, int faceUp);
extern void func_ov020_021db884(int player, u16 cardId);
extern void Ov020_QueueWait(int threshold);
extern int Ov020_DestroySlot(Ov020Effect *effect, int player, int slot);

int Ov020_ResolveTrapProtection(Ov020Effect *effect, Ov020Effect *previous) {
    int location;
    int player;
    int slot;
    u16 id;
    int i;

    if (effect->effectNegated) {
        return 0;
    }
    if (previous == 0) {
        return 0;
    }
    if (previous->player == effect->player) {
        return 0;
    }
    if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.player
            + Ov020_GetSlot(effect->player, effect->slot)->card.index * 2) {
        return 0;
    }
    switch (previous->id) {
    case 0xffa:
    case 0x1086:
    case 0x12e6:
    case 0x132d:
    case 0x134c:
    case 0x134d:
    case 0x1364:
    case 0x149b:
    case 0x16b8:
        Ov020_IsTargetStillThere(previous, 0, &location);
        player = location & 0xff;
        slot = ((u16)location >> 8) & 0xff;
        id = Ov020_GetSlot(player, slot)->card.id;
        if (id == 0) {
            return 0;
        }
        if (player == effect->player && slot == effect->slot) {
            return 0;
        }
        if (Card_GetType(id) == 0x17) {
            if (Ov020_GetSlot(player, slot)->faceUp == 0) {
                func_ov020_021d3c04(player, slot, 1);
                func_ov020_021db884(effect->player, id);
                Ov020_QueueWait(30);
                func_ov020_021d3c04(player, slot, 0);
            }
            Ov020_DestroySlot(effect, effect->player, effect->slot);
        }
        previous->trapsProtected = 1;
        return 0;
    case 0x11f0:
        for (i = 0; i < 2; i++) {
            Ov020_IsTargetStillThere(previous, i, &location);
            player = location & 0xff;
            slot = ((u16)location >> 8) & 0xff;
            id = Ov020_GetSlot(player, slot)->card.id;
            /* The original tests unkC twice. */
            if (id != 0 && Card_GetType(id) == 0x17
                    && Ov020_GetSlot(player, slot)->faceUp == 0
                    && Ov020_GetSlot(player, slot)->faceUp == 0) {
                func_ov020_021d3c04(player, slot, 1);
                func_ov020_021db884(effect->player, id);
                Ov020_QueueWait(30);
                func_ov020_021d3c04(player, slot, 0);
            }
        }
        previous->trapsProtected = 1;
        return 0;
    case 0x1246:
    case 0x131b:
    case 0x131c:
    case 0x1321:
        for (i = 5; i <= 10; i++) {
            id = Ov020_GetSlot(effect->player, i)->card.id;
            if (id != 0 && Card_GetType(id) == 0x17
                    && Ov020_GetSlot(effect->player, i)->faceUp == 0) {
                func_ov020_021d3c04(effect->player, i, 1);
                func_ov020_021db884(effect->player, id);
                Ov020_QueueWait(30);
                func_ov020_021d3c04(effect->player, i, 0);
            }
        }
        previous->trapsProtected = 1;
        return 0;
    }
    return 0;
}
