#include "../game/ov020_player.h"

extern int Card_CannotChangeControl(int x);
extern int func_ov020_021be608(int player, int slot, int a);
extern int Ov020_FindFreeMonsterZone(int player);
extern int Ov020_IsTrapMonster(int player, int slot);
extern int Ov020_FindFreeSpellZone(int player);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);
extern void Ov020_QueueMoveSlot(u16 source, u16 destination);

int func_ov020_021d4b84(int player, int slot) {
    int controller;
    int freeSlot;

    if ((~((Ov020_GetSlot(player, slot)->flags >> 1) & 1) &
            (Ov020_GetSlot(player, slot)->faceUp &
             ~((Ov020_GetSlot(player, slot)->flags >> 5) & 1))) != 0) {
        if (Card_CannotChangeControl(Ov020_GetSlot(player, slot)->card.id) != 0) {
            return 0;
        }
    }
    if (Ov020_GetSlot(player, slot)->card.id != 0) {
        controller = func_ov020_021be608(player, slot, 0);
        if (controller != player) {
            freeSlot = Ov020_FindFreeMonsterZone(controller);
            if (Ov020_IsTrapMonster(player, slot) != 0) {
                if (Ov020_FindFreeSpellZone(1 - player) < 0) {
                    freeSlot = -1;
                }
            }
            if (freeSlot == -1) {
                Ov020_DestroySlotBySourceId(player, slot, 1, 0);
            } else {
                Ov020_QueueMoveSlot((u16)((u8)player | ((u8)slot << 8)),
                        (u16)((u8)controller | ((u8)freeSlot << 8)));
            }
            return 1;
        }
    }
    return 0;
}
