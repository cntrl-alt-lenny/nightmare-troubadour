#include "../game/ov020_battle.h"
#include "../game/ov020_saved_slots.h"

extern int Card_IsToken(int id);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int Ov020_CountActiveCards(int id);
extern void func_ov020_021d6094(Ov020Slot *saved, int player, int slot, int flags);

int func_ov020_021d4c94(Ov020Effect *effect, int combatant, int flags) {
    int player = combatant == 0 ? gOv020_Battle.player : gOv020_Battle.other;
    int slot = combatant == 0 ? gOv020_Battle.slot : gOv020_Battle.otherSlot;
    u16 id = gOv020_SavedBattleSlots[combatant].card.id;

    if (Ov020_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    if (id != 0) {
        if (Card_IsToken(id) != 0) {
            Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x30),
                    (u16)((slot & 0xff) | 0xff00), 0, 0);
        } else {
            if (effect->player != player) {
                flags |= 1;
            }
            Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x32),
                    (u16)((slot & 0xff) | 0xff00), (u16)flags, 0);
        }
        if (Ov020_CountActiveCards(0x1332) != 0) {
            flags |= 0x10000;
        }
        func_ov020_021d6094(&gOv020_SavedBattleSlots[combatant], player, slot, flags);
        return 1;
    }
    return 0;
}
