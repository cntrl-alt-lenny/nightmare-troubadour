#include "../game/ov020_player.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_shared.h"

extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void func_ov020_02227f90(int side, int count);
extern int Card_IsMonster(int id);
extern void func_ov020_02226ffc(int side, int count);
extern void func_ov020_021d7158(SlotDepartureEvent details, Ov020Slot *saved, int c);
extern void func_ov020_0221ea74(int event, u32 details);
extern int Ov020_CountActiveCards(int id);
extern void func_ov020_021d6094(Ov020Slot *saved, int player, int slot, int flags);

void func_ov020_021d50d8(Ov020Slot *saved, u32 event) {
    /* The original reads the fields in the incoming word and forwards the same word. */
    SlotDepartureEvent *details = (SlotDepartureEvent *)&event;
    int player = details->controller;
    int slot = details->slot;
    int opposingPlayers = details->sourcePlayer != player;
    int toGrave = details->destination == 0xe;
    int flags;

    if (saved->card.id == 0) {
        return;
    }
    if (slot >= 5) {
        return;
    }
    Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x31), (u16)slot,
        (u16)!toGrave, (u16)(opposingPlayers ? 1 : 0));
    if (toGrave) {
        func_ov020_02227f90(saved->card.player, 1);
        if (Card_IsMonster(saved->card.id) != 0) {
            func_ov020_02226ffc(saved->card.player, 1);
        }
    }
    func_ov020_021d7158(*details, saved, 0);
    func_ov020_0221ea74(0x16, event);
    flags = 6;
    if (opposingPlayers) {
        flags |= 1;
    }
    if (Ov020_CountActiveCards(0x1332) != 0) {
        flags |= 0x10000;
    }
    func_ov020_021d6094(saved, player, slot, flags);
}
