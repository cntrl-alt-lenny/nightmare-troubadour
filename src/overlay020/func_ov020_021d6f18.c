#include "game/ov020_battle.h"
#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

extern Ov020_0227f9c0 data_ov020_0227f9c0[];
extern int Card_IsToken(int id);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int Ov020_CountActiveCards(int id);
extern void func_ov020_021d8318(Ov020_0227f9c0 *saved, int player, int slot, int flags);

int func_ov020_021d6f18(Ov020Effect *effect, int combatant, int flags) {
    int player = combatant == 0 ? gOv020_Battle.player : gOv020_Battle.other;
    int slot = combatant == 0 ? gOv020_Battle.slot : gOv020_Battle.otherSlot;
    u16 id = data_ov020_0227f9c0[combatant].unk0;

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
        func_ov020_021d8318(&data_ov020_0227f9c0[combatant], player, slot, flags);
        return 1;
    }
    return 0;
}
