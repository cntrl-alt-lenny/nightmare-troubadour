#include "game/ov020_slot_effects.h"
#include "game/ov020_battle.h"
#include "game/ov020_effect_steps.h"
#include "game/ov020_turn_view.h"

extern AttackSnapshot data_ov020_0227f9f0;

extern void func_ov020_02232e70(AttackSnapshot *snapshot);
extern int Ov020_CountActiveCards(int id);
extern int Ov020_GetSlotLinkKind(int player, int slot, int sourcePlayer, int sourceSlot);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern int func_ov020_02232c54(int player);
extern void Ov020_QueueSetDuelFlag(int a, int b);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);
extern void func_ov020_02220e5c(int event, u32 details);

int func_ov020_02231238(int player) {
    int other = gOv020_Battle.other;
    int event = gOv020_Battle.replay ? 0x13 : 0x12;
    int slot;
    int opponent;
    int id;
    int active;

    switch (data_ov020_0228204c.battleStepState) {
    case 0:
        func_ov020_02232e70(&data_ov020_0227f9f0);
        data_ov020_0228204c.battleStepState++;
        return 0;
    case 1:
        if (Ov020_CountActiveCards(0x1469) != 0) {
            Ov020_QueueAddPlayerEffect(player, 0x1469, 1,
                    (u16)(Ov020_GetSlot(player, gOv020_Battle.slot)->card.player +
                          (Ov020_GetSlot(player, gOv020_Battle.slot)->card.index << 1)));
        }
        data_ov020_0228204c.battleStepState++;
        return 0;
    case 2:
        opponent = 1 - player;
        for (slot = 5; slot < 10; slot++) {
            if (Ov020_GetSlot(opponent, slot)->card.id == 0x1381 &&
                    (~((Ov020_GetSlot(opponent, slot)->flags >> 1) & 1) &
                     (Ov020_GetSlot(opponent, slot)->faceUp &
                      ~((Ov020_GetSlot(opponent, slot)->flags >> 5) & 1))) != 0 &&
                    Ov020_GetSlotLinkKind(player, gOv020_Battle.slot, opponent, slot) == 0) {
                func_ov020_021ddc08(opponent, Ov020_GetSlot(opponent, slot)->card.id, slot);
                Ov020_QueueAddSlotEffect(player, gOv020_Battle.slot,
                        (u16)((u8)opponent | ((u8)slot << 8)), 7, 0);
            }
        }
        data_ov020_0228204c.battleStepState++;
        return 0;
    case 3:
        if (func_ov020_02232c54(player) != 0) {
            return 0;
        }
        if (gOv020_Battle.replay == 0) {
            Ov020_QueueSetDuelFlag(1, 1);
        }
        active = 0;
        id = Ov020_GetSlot(player, gOv020_Battle.slot)->card.id;
        switch (id) {
        case 0x158d:
            if (event == 0x12) {
                active = 1;
            }
            break;
        case 0x154c:
            active = 1;
            break;
        }
        if (active) {
            func_ov020_021e04ec((((u32)player << 31) & 0x80000000) |
                                        (((u32)event << 25) & 0x7e000000) | 0x200000 |
                                        (((u32)gOv020_Battle.slot << 16) & 0x1f0000) |
                                        (Ov020_GetSlot(player, gOv020_Battle.slot)->card.id & 0xffff),
                    (u16)(Ov020_GetSlot(player, gOv020_Battle.slot)->card.player +
                          (Ov020_GetSlot(player, gOv020_Battle.slot)->card.index << 1)),
                    0);
        }
        for (slot = 5; slot < 10; slot++) {
            id = Ov020_GetSlot(other, slot)->card.id;
            if ((id == 0x13f9 || (id == 0x153f && event == 0x12)) &&
                    (~((Ov020_GetSlot(other, slot)->flags >> 1) & 1) &
                     (Ov020_GetSlot(other, slot)->faceUp &
                      ~((Ov020_GetSlot(other, slot)->flags >> 5) & 1))) != 0) {
                func_ov020_021e04ec((((u32)other << 31) & 0x80000000) |
                                            (((u32)event << 25) & 0x7e000000) | 0x200000 |
                                            (((u32)slot << 16) & 0x1f0000) |
                                            (Ov020_GetSlot(other, slot)->card.id & 0xffff),
                        (u16)(Ov020_GetSlot(other, slot)->card.player +
                              (Ov020_GetSlot(other, slot)->card.index << 1)),
                        0);
            }
        }
        func_ov020_02220e5c((u16)event, 0);
        data_ov020_0228204c.battleStepState++;
        return 0;
    }
    return func_ov020_02232c54(player) == 0;
}
