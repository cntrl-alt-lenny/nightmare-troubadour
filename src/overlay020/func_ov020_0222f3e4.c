#include "game/ov020_battle.h"
#include "game/ov020_effect_steps.h"
#include "game/ov020_turn_view.h"

#define AFTER_DAMAGE_EVENT(player, slot, id) \
    ((((player) << 31) & 0x80000000) | 0x2a200000 | (((slot) << 16) & 0x1f0000) | ((id) & 0xffff))

extern int func_ov020_021e04ec(u32 packed, int copy, int value);
extern int func_ov020_021c491c(Ov020BattleCard *side);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int func_ov020_021c6c50(int player, int slot);
extern int Card_GetFlipKind(int id);
extern int Ov020_CheckPackedEffectActivation(u32 packed, int copy, int value);

int func_ov020_0222f3e4(int player) {
    int other = gOv020_Battle.other;
    Ov020BattleCard *attacker = &data_ov020_0227f948[player];
    Ov020BattleCard *target = &data_ov020_0227f948[1 - player];
    u32 event;
    int trigger;
    FlipEvent flip;

    if (gOv020_Battle.direct != 0) {
        return 1;
    }

    switch (data_ov020_0228204c.battleStepState) {
    case 0:
        event = AFTER_DAMAGE_EVENT(other, gOv020_Battle.otherSlot, target->id);
        if (target->id == 0x1770 && gOv020_Battle.revealedId != 0) {
            func_ov020_021e04ec(event, (u16)target->packed, 0);
        }
        data_ov020_0228204c.battleStepState++;
        return 0;
    case 1:
        event = AFTER_DAMAGE_EVENT(player, gOv020_Battle.slot, attacker->id);
        trigger = 0;
        switch (attacker->id) {
        case 0x10a6:
            trigger = 1;
            break;
        case 0x112f:
        case 0x1135:
            if (func_ov020_021c491c(attacker) != 0) {
                func_ov020_021ddc08(player, (u16)attacker->id, gOv020_Battle.slot);
                Ov020_QueueCommand((u16)((other ? 0x8000 : 0) | 0x45),
                        (u16)gOv020_Battle.otherSlot, 5, 0);
            }
            break;
        case 0x172c:
            trigger = attacker->destroy != 0 && player != other;
            break;
        case 0x1657:
            if (player != other) {
                trigger = 1;
            }
            break;
        }
        if (trigger) {
            func_ov020_021e04ec(event, (u16)attacker->packed, 0);
        }

        event = AFTER_DAMAGE_EVENT(other, gOv020_Battle.otherSlot, target->id);
        trigger = 0;
        switch (target->id) {
        case 0x1130:
            if (func_ov020_021c491c(target) != 0 &&
                    func_ov020_021c6c50(player, gOv020_Battle.slot) != 7) {
                func_ov020_021ddc08(other, (u16)target->id, gOv020_Battle.otherSlot);
                Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x45),
                        (u16)gOv020_Battle.slot, 3, 0);
            }
            break;
        case 0x1208:
            if (func_ov020_021c491c(target) != 0 &&
                    func_ov020_021c6c50(player, gOv020_Battle.slot) != 2) {
                func_ov020_021ddc08(other, (u16)target->id, gOv020_Battle.otherSlot);
                Ov020_QueueAddSlotEffect(gOv020_Battle.player, gOv020_Battle.slot,
                        (u16)target->id, 0x21, 0);
            }
            break;
        case 0x13b1:
            trigger = attacker->destroy != 0 && player != other;
            break;
        case 0x172c:
            trigger = target->destroy != 0 && player != other;
            break;
        case 0x1657:
            if (player != other) {
                trigger = 1;
            }
            break;
        case 0x10a6:
        case 0x1310:
        case 0x14f1:
        case 0x16bf:
            trigger = 1;
            break;
        }
        if (trigger) {
            func_ov020_021e04ec(event, (u16)target->packed, 0);
        }
        if (gOv020_Battle.revealedId != 0 && Card_GetFlipKind(gOv020_Battle.revealedId) != 0) {
            flip.bits.copy = target->packed;
            flip.bits.player = other;
            flip.bits.slot = target->slot;
            flip.bits.revealed = 1;
            flip.bits.mode = target->mode;
            flip.bits.unk15 = 0;
            if (Ov020_CheckPackedEffectActivation(event, flip.bits.copy, flip.packed) != 0) {
                Ov020_QueueCommand((u16)((other ? 0x8000 : 0) | 0x5f),
                        (u16)gOv020_Battle.revealedId, 1, 0);
                func_ov020_021e04ec(event, (u16)target->packed, flip.packed);
            }
        }
        return 1;
    }
    return 1;
}
