#include "game/ov020_battle.h"
#include "game/ov020_saved_slots.h"

typedef struct {
    int player;
    int slot;
    u8 pad8[0x28 - 0x8];
} Unk_0227f948;

extern Unk_0227f948 data_ov020_0227f948[];
extern int Ov020_CountActiveCards(int id);
extern int Card_IsToken(int id);
extern int func_ov020_021c491c(Unk_0227f948 *side);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void func_ov020_0222a378(int side, int count);
extern int Card_IsMonster(int id);
extern void func_ov020_022293e4(int side, int count);
extern void func_ov020_021d93dc(SlotDepartureEvent details, Ov020Slot *saved, int c);
extern void func_ov020_02220e5c(int event, u32 details);
extern void func_ov020_021d8318(Ov020Slot *saved, int player, int slot, int flags);

int func_ov020_021d7084(Ov020Effect *effect, int battleSide) {
    int player = battleSide == 0 ? gOv020_Battle.player : gOv020_Battle.other;
    int slot = battleSide == 0 ? gOv020_Battle.slot : gOv020_Battle.otherSlot;
    Ov020Slot *saved = &gOv020_SavedBattleSlots[battleSide];
    int id = saved->card.id;

    if (Ov020_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    if (id != 0) {
        int flags = (Ov020_CountActiveCards(0x1332) ? 0x10000 : 0) + 2;
        int removed = (flags & 0x10000) > 0;
        int toGrave = !removed && Card_IsToken(id) == 0;
        int byOther = effect->player != player;
        SlotDepartureEvent event = {0};

        if (id == 0x16f8) {
            if (func_ov020_021c491c(&data_ov020_0227f948[gOv020_Battle.player ^ battleSide]) != 0) {
                toGrave = 0;
                removed = 1;
            }
        }
        event.copy = saved->card.player + saved->card.index * 2;
        event.controller = player;
        event.slot = slot;
        event.battlePosition = saved->battlePosition;
        event.faceUp = saved->faceUp;
        event.sourcePlayer = player ^ byOther;
        event.countsAsDestroyed = 1;
        event.skipCheck = 0;
        event.destination = toGrave ? 0xe : 0xf;
        if (byOther) {
            flags |= 1;
        }
        Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x30), (u16)((slot & 0xff) | 0xff00),
            (u16)removed, (u16)flags);
        if (toGrave) {
            func_ov020_0222a378(saved->card.player, 1);
            if (Card_IsMonster(id) != 0) {
                func_ov020_022293e4(saved->card.player, 1);
            }
        }
        func_ov020_021d93dc(event, saved, 0);
        if (Card_IsToken(id) == 0) {
            func_ov020_02220e5c(0x1b, event.raw);
        }
        func_ov020_021d8318(saved, player, slot, flags);
        return 1;
    }
    return 0;
}
