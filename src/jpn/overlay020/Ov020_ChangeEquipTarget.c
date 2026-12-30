#include "../game/ov020_effects.h"
#include "../game/ov020_queue.h"
#include "../game/ov020_slot_effects.h"

extern void Ov020_QueueLinkSlots(int player, unsigned short source, unsigned short target, int kind);

/* Moves the link of an equip card to another slot and keeps its kind. Both arguments hold the
 * player in the low byte and the slot in the high byte. */
void Ov020_ChangeEquipTarget(u16 equip, u16 target) {
    int player = (u8)equip;
    int slot = (equip >> 8) & 0xff;
    int kind;
    int oldTarget = Ov020_GetEquippedSlot(player, slot);

    if (oldTarget == NO_LINK) {
        kind = FIRST_ATTACHMENT_KIND;
    } else {
        int oldPlayer = (u8)oldTarget;
        int oldSlot = (oldTarget >> 8) & 0xff;

        kind = Ov020_GetSlotLinkKind(oldPlayer, oldSlot, player, slot);
        Ov020_QueueRemoveSlotLinkBySource(oldPlayer, oldSlot, equip, 1);
    }
    Ov020_QueueLinkSlots(player, equip, target, kind);
}
