#include "../game/ov020_battle.h"

#define LOCATION(player, slot) ((u16)((u8)(player) | ((u8)(slot) << 8)))
extern int Ov020_FindFreeSpellZone(int player);
extern void Ov020_QueueMoveSlot(u16 source, u16 destination);
extern void Ov020_QueueEquipLink(int player, u16 equip, u16 target);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

int func_ov020_02202488(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int zone = Ov020_FindFreeSpellZone(effect->player);

    if (zone >= 0) {
        Ov020_QueueMoveSlot(LOCATION(effect->player, effect->slot),
                LOCATION(gOv020_Battle.other, zone));
        Ov020_QueueEquipLink(effect->player, LOCATION(gOv020_Battle.other, zone),
                LOCATION(gOv020_Battle.player, gOv020_Battle.slot));
    } else {
        Ov020_DestroySlotBySourceId(effect->player, effect->slot, 0, effect->id);
    }
    Ov020_QueueCommand(0x1e, 0, 0, 0);
    return 0;
}
