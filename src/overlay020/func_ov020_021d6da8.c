#include "game/ov020_effect.h"
#include "game/ov020_saved_slots.h"

typedef struct {
    int player;
    int other;
    int direct;
    int padC[4];
    int slot;
    int otherSlot;
} Ov020Battle;

/* A card location packed into one command argument. */
#define MOVE_LOCATION(player, area, index) \
    (((player) & 1) | (((area) & 0x1f) << 1) | ((index) << 6))

extern Ov020Battle gOv020_Battle;
extern int Card_IsToken(int id);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int Ov020_CountActiveCards(int id);
extern void func_ov020_021d8318(Ov020Slot *saved, int player, int slot, int flags);

int func_ov020_021d6da8(Ov020Effect *effect, int combatant) {
    int flags = 0;
    int player = combatant == 0 ? gOv020_Battle.player : gOv020_Battle.other;
    int slot = combatant == 0 ? gOv020_Battle.slot : gOv020_Battle.otherSlot;
    int id = gOv020_SavedBattleSlots[combatant].card.id;

    if (Ov020_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    if (id != 0) {
        if (Card_IsToken(id) != 0) {
            Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x30),
                    (u16)((slot & 0xff) | 0xff00), 0, 0);
        } else {
            int effectPlayer = effect->player;
            int owner = gOv020_SavedBattleSlots[combatant].card.player;

            if (effectPlayer != player) {
                flags |= 1;
            }
            Ov020_QueueCommand(0x3f, (u16)MOVE_LOCATION(player, slot, 0xff),
                    (u16)MOVE_LOCATION(owner, 0xd, 1), (u16)flags);
        }
        if (Ov020_CountActiveCards(0x1332) != 0) {
            flags |= 0x10000;
        }
        func_ov020_021d8318(&gOv020_SavedBattleSlots[combatant], player, slot, flags);
        return 1;
    }
    return 0;
}
