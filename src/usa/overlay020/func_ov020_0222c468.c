#include "../game/ov020_effect_steps.h"
#include "../game/ov020_events.h"
#include "../game/ov020_slot_effects.h"
#include "../game/ov020_display_commands.h"
#include "../game/ov020_battle.h"
#include "../game/ov020_saved_slots.h"
#include "../game/ov020_turn_view.h"

#define DEPARTURE_TRIGGER(player, slot, id) \
    ((((unsigned int)(player) << 31) & 0x80000000) | 0x2c200000 | (((slot) << 16) & 0x1f0000) | ((id) & 0xffff))

extern int func_ov020_021c2860(Ov020BattleCard *side);
extern int func_ov020_02227e00(int player);
extern int Ov020_CountFaceUpCardsOf(int player, int id);
extern int Card_IsMonster(int id);
extern void func_ov020_021dbb4c(int player, u16 a, int b);
extern void Ov020_BeginEventGroup(void);
extern int func_ov020_021d4fc8(Ov020Effect *effect, int battleSide);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);
extern int Card_IsToken(int id);
extern int Ov020_CountActiveCards(int id);
extern void func_ov020_021d52a0(Ov020Slot *saved, u32 event);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern u16 Ov020_GetCaptureSource(int player, int slot);
extern void func_ov020_021d40c0(int player, int slot);
extern u16 func_ov020_021ba624(int player, int slot, int requireActive);
extern void Ov020_EndEventGroup(void);

int func_ov020_0222c468(int player) {
    int opponent = 1 - player;
    int other = gOv020_Battle.other;
    Ov020BattleCard *attacker = &data_ov020_0227d568[player];
    Ov020BattleCard *target = &data_ov020_0227d568[opponent];
    Ov020Slot *attackerCard = attacker->destroy != 0
        ? gOv020_SavedBattleSlots : Ov020_GetSlot(player, attacker->slot);
    Ov020Slot *targetCard = target->destroy != 0
        ? &gOv020_SavedTargetSlot : Ov020_GetSlot(other, target->slot);
    int attackerDestroyed = attacker->unk20 == 0 && attacker->destroy != 0 &&
        gOv020_Battle.savedSlots[0].card.id != 0;
    int targetDestroyed = target->unk20 == 0 && target->destroy != 0 &&
        gOv020_Battle.savedSlots[1].card.id != 0;
    int attackerPresent = attacker->packed ==
        Ov020_GetSlot(player, attacker->slot)->card.player +
        Ov020_GetSlot(player, attacker->slot)->card.index * 2;
    int targetPresent = target->packed ==
        Ov020_GetSlot(other, target->slot)->card.player +
        Ov020_GetSlot(other, target->slot)->card.index * 2;

    if (gOv020_Battle.direct != 0) {
        return 1;
    }

    switch (data_ov020_0227fc6c.battleStepState) {
    case 0:
        if (func_ov020_021c2860(attacker) != 0) {
            switch (attacker->id) {
            case 0x13a4:
                if (func_ov020_02227e00(player) != 0) {
                    attacker->unk20 = 1;
                }
                break;
            case 0x147a:
                if (Ov020_CountFaceUpCardsOf(player, 0x146f) == 0) {
                    attacker->unk20 = 1;
                }
                break;
            }
        }
        if (func_ov020_021c2860(target) != 0) {
            switch (target->id) {
            case 0x13a4:
                if (func_ov020_02227e00(other) != 0) {
                    target->unk20 = 1;
                }
                break;
            case 0x147a:
                if (Ov020_CountFaceUpCardsOf(other, 0x146f) == 0) {
                    target->unk20 = 1;
                }
                break;
            }
        }
        data_ov020_0227fc6c.battleStepState++;
        return 0;
    case 1:
        if (attackerDestroyed) {
            switch (attacker->id) {
            case 0x13ad:
            case 0x13b0:
            case 0x13b4:
                if (targetPresent) {
                    Ov020_QueueAddSlotEffect(other, gOv020_Battle.otherSlot, (u16)attacker->id, 4, 0);
                }
                break;
            }
        }
        if (attackerDestroyed && func_ov020_021c2860(target) != 0) {
            switch (target->id) {
            case 0x12a0:
                if (targetPresent) {
                    Ov020_QueueAddSlotEffect(other, gOv020_Battle.otherSlot, (u16)target->id, 1, 0);
                }
                break;
            case 0x12a6:
                if (targetPresent && Card_IsMonster(attacker->id) != 0) {
                    Ov020_QueueAddSlotEffect(other, gOv020_Battle.otherSlot, 0x12a6, 3,
                            (u16)((u8)attacker->packed | ((u8)other << 8)));
                }
                break;
            case 0x1415:
                Ov020_QueueAddPlayerEffect(other, 0x1415, 1,
                        (u16)(attackerCard->card.player + attackerCard->card.index * 2));
                break;
            case 0x147d:
                if (targetPresent) {
                    func_ov020_021dbb4c(other, (u16)target->id, gOv020_Battle.otherSlot);
                    Ov020_QueueAddSlotEffect(other, gOv020_Battle.otherSlot, 0x147d, 3, 0);
                }
                break;
            }
        }
        if (targetDestroyed) {
            switch (target->id) {
            case 0x13ad:
            case 0x13b0:
            case 0x13b4:
                if (attackerPresent) {
                    Ov020_QueueAddSlotEffect(player, gOv020_Battle.slot, (u16)target->id, 4, 0);
                }
                break;
            }
        }
        if (targetDestroyed && func_ov020_021c2860(attacker) != 0) {
            switch (attacker->id) {
            case 0x12a0:
                if (attackerPresent) {
                    Ov020_QueueAddSlotEffect(player, gOv020_Battle.slot, (u16)attacker->id, 1, 0);
                }
                break;
            case 0x12a6:
                if (attackerPresent && Card_IsMonster(target->id) != 0) {
                    Ov020_QueueAddSlotEffect(player, gOv020_Battle.slot, 0x12a6, 3,
                            (u16)((u8)target->packed | ((u8)player << 8)));
                }
                break;
            case 0x1415:
                Ov020_QueueAddPlayerEffect(player, 0x1415, 1,
                        (u16)(targetCard->card.player + targetCard->card.index * 2));
                break;
            case 0x147d:
                if (attackerPresent) {
                    func_ov020_021dbb4c(player, (u16)attacker->id, gOv020_Battle.slot);
                    Ov020_QueueAddSlotEffect(player, gOv020_Battle.slot, 0x147d, 3, 0);
                }
                break;
            }
        }
        data_ov020_0227fc6c.battleStepState++;
        return 0;
    case 2:
        Ov020_BeginEventGroup();
        if (attacker->unk20 != 0) {
            if (attacker->destroy != 0) {
                Ov020Effect effect = {0};

                effect.player = (u16)player;
                func_ov020_021d4fc8(&effect, 0);
            } else {
                Ov020_DestroySlotBySourceId(player, attacker->slot, 0, 0);
            }
        } else if (attackerDestroyed) {
            SlotDepartureEvent event = {0};
            int trigger;

            event.copy = attacker->packed;
            event.sourcePlayer = other;
            event.controller = player;
            event.slot = attacker->slot;
            event.faceUp = 1;
            event.battlePosition = attacker->mode;
            event.countsAsDestroyed = 1;
            event.battleLoss = 1;
            event.destination = 0xe;
            if (Card_IsToken(attacker->id) != 0 ||
                    (attacker->id == 0x16f8 && func_ov020_021c2860(attacker) != 0) ||
                    Ov020_CountActiveCards(0x1332) != 0) {
                event.destination = 0xf;
            }
            if (func_ov020_021c2860(target) != 0) {
                switch (target->id) {
                case 0x147a:
                case 0x16f8:
                    event.destination = 0xf;
                    break;
                }
            }
            func_ov020_021d52a0(attackerCard, event.raw);
            trigger = 0;
            switch (target->id) {
            case 0x147a:
            case 0x158f:
            case 0x16c5:
                trigger = targetPresent;
                break;
            }
            if (trigger) {
                func_ov020_021de420(DEPARTURE_TRIGGER(target->player, target->slot, target->id),
                        (u16)target->packed, event.raw);
            }
        }
        if (target->unk20 != 0) {
            if (target->destroy != 0) {
                Ov020Effect effect = {0};

                effect.player = (u16)other;
                func_ov020_021d4fc8(&effect, 1);
            } else {
                Ov020_DestroySlotBySourceId(other, target->slot, 0, 0);
            }
        } else if (targetDestroyed) {
            SlotDepartureEvent event = {0};
            int trigger;

            event.copy = target->packed;
            event.sourcePlayer = player;
            event.controller = other;
            event.slot = target->slot;
            event.faceUp = 1;
            event.battlePosition = target->mode;
            event.countsAsDestroyed = 1;
            event.battleLoss = 1;
            event.destination = 0xe;
            if (Card_IsToken(target->id) != 0 ||
                    (target->id == 0x16f8 && func_ov020_021c2860(target) != 0) ||
                    Ov020_CountActiveCards(0x1332) != 0) {
                event.destination = 0xf;
            }
            if (func_ov020_021c2860(attacker) != 0) {
                switch (attacker->id) {
                case 0x147a:
                case 0x16f8:
                    event.destination = 0xf;
                    break;
                }
            }
            trigger = 0;
            switch (attacker->id) {
            case 0x147a:
            case 0x158f:
            case 0x1641:
            case 0x16c5:
                trigger = attackerPresent;
                break;
            }
            if (trigger) {
                func_ov020_021de420(DEPARTURE_TRIGGER(attacker->player, attacker->slot, attacker->id),
                        (u16)attacker->packed, event.raw);
            }
            func_ov020_021d52a0(targetCard, event.raw);
        }
        if (Ov020_SlotHasEffect(player, gOv020_Battle.slot, 0x1281) != 0 &&
                Ov020_GetCaptureSource(player, gOv020_Battle.slot) != 0xffff) {
            func_ov020_021d40c0(player, gOv020_Battle.slot);
        }
        if (Ov020_SlotHasEffect(other, gOv020_Battle.otherSlot, 0x1281) != 0 &&
                Ov020_GetCaptureSource(other, gOv020_Battle.otherSlot) != 0xffff) {
            func_ov020_021d40c0(other, gOv020_Battle.otherSlot);
        }
        if (Ov020_SlotHasEffect(player, gOv020_Battle.slot, 0x15b3) != 0) {
            int source = func_ov020_021ba624(player, gOv020_Battle.slot, 1);

            if (source != 0xffff) {
                int sourceSlot = (u8)(source >> 8);
                int sourcePlayer = (u8)source;

                Ov020_DestroySlotBySourceId(sourcePlayer, sourceSlot, 0,
                        Ov020_GetSlot(sourcePlayer, sourceSlot)->card.id);
            }
        }
        if (Ov020_SlotHasEffect(other, gOv020_Battle.otherSlot, 0x15b3) != 0) {
            int source = func_ov020_021ba624(other, gOv020_Battle.otherSlot, 1);

            if (source != 0xffff) {
                int sourceSlot = (u8)(source >> 8);
                int sourcePlayer = (u8)source;

                Ov020_DestroySlotBySourceId(sourcePlayer, sourceSlot, 0,
                        Ov020_GetSlot(sourcePlayer, sourceSlot)->card.id);
            }
        }
        if (attackerPresent && attacker->atk < target->def && target->mode != 0 &&
                func_ov020_021c2860(target) != 0 && target->id == 0x16b7) {
            func_ov020_021dbb4c(other, 0x16b7, gOv020_Battle.otherSlot);
            Ov020_DestroySlotBySourceId(player, gOv020_Battle.slot, 1, 0x16b7);
        }
        if (attackerPresent && Ov020_SlotHasEffect(player, gOv020_Battle.slot, 0x1493) != 0) {
            Ov020_QueueShowCardEffect(opponent, 0x1493);
            Ov020_DestroySlotBySourceId(player, gOv020_Battle.slot, 1, 0x1493);
        }
        if (attackerPresent && Ov020_SlotHasEffect(player, gOv020_Battle.slot, 0x162e) != 0) {
            Ov020_QueueShowCardEffect(opponent, 0x162e);
            Ov020_DestroySlotBySourceId(player, gOv020_Battle.slot, 1, 0x162e);
        }
        if (attackerPresent && Ov020_SlotHasEffect(player, gOv020_Battle.slot, 0x1883) != 0) {
            Ov020_QueueShowCardEffect(opponent, 0x1883);
            Ov020_DestroySlotBySourceId(player, gOv020_Battle.slot, 1, 0x1883);
        }
        if (Ov020_SlotHasEffect(other, gOv020_Battle.otherSlot, 0x1140) != 0 && targetPresent) {
            func_ov020_021dbb4c(player, (u16)attacker->id, gOv020_Battle.slot);
            Ov020_DestroySlotBySourceId(other, gOv020_Battle.otherSlot, 1, attacker->id);
        }
        Ov020_EndEventGroup();
        data_ov020_0227fc6c.battleStepState++;
        return 0;
    }
    return 1;
}
