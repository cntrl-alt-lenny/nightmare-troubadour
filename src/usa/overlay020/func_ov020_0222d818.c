#include "../game/ov020_events.h"
#include "../game/ov020_battle.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_turn_view.h"

extern void Ov020_BeginEventGroup(void);
extern void func_ov020_0221ecfc(int event, u32 details);
extern void Ov020_EndEventGroup(void);
extern int func_ov020_021c2860(Ov020BattleCard *side);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effectId, int value);
extern void func_ov020_021dbb4c(int player, u16 a, int b);
extern int func_ov020_021d4fc8(Ov020Effect *effect, int battleSide);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);
extern void func_ov020_021dacb4(Ov020BattleDamage *damage);
extern int func_ov020_02228494(void);

int func_ov020_0222d818(int player) {
    int other = gOv020_Battle.other;
    Ov020BattleCard *attacker = &data_ov020_0227d568[player];
    Ov020BattleCard *target = &data_ov020_0227d568[1 - player];
    int i;

    switch (data_ov020_0227fc6c.battleStepState) {
    case 0:
        if (gOv020_Battle.shortRoute == 0) {
            DamageEvent event;

            Ov020_BeginEventGroup();
            for (i = 0; i < 2; i++) {
                u32 amount = gOv020_Battle.damage[i].amount;

                if (amount != 0) {
                    if (amount > 0xffff) {
                        amount = 0xffff;
                    }
                    event.bits.amount = amount;
                    event.bits.source = gOv020_Battle.damage[i].source;
                    event.bits.slot = gOv020_Battle.damage[i].slot;
                    event.bits.target = gOv020_Battle.damage[i].target;
                    event.bits.targetSlot = gOv020_Battle.damage[i].targetSlot;
                    func_ov020_0221ecfc(0xe, event.packed);
                }
            }
            Ov020_EndEventGroup();
        }
        data_ov020_0227fc6c.battleStepState++;
        return 0;
    case 1:
        if (func_ov020_021c2860(attacker) != 0) {
            switch (attacker->id) {
            case 0x12ac:
                Ov020_QueueRemoveSlotEffect(player, gOv020_Battle.slot, 0x12ac, 1);
                break;
            case 0x13cb:
                if (gOv020_Battle.direct == 0 && data_ov020_0227fc6c.turnPlayer == player &&
                        data_ov020_0227fc6c.phase == 3 && target->destroy == 0) {
                    func_ov020_021dbb4c(player, (u16)attacker->id, gOv020_Battle.slot);
                    Ov020_QueueAddSlotEffect(other, gOv020_Battle.otherSlot, (u16)attacker->id, 2, 0);
                }
                break;
            }
        }
        if (gOv020_Battle.direct == 0 && func_ov020_021c2860(target) != 0) {
            switch (target->id) {
            case 0x129a:
                if (target->mode == 0 && player != other) {
                    if (target->destroy != 0) {
                        Ov020Effect request = {0};

                        request.id = target->id;
                        request.player = (u16)other;
                        func_ov020_021d4fc8(&request, 1);
                    } else {
                        Ov020_DestroySlotBySourceId(other, gOv020_Battle.otherSlot, 0, 0);
                    }
                }
                break;
            }
        }
        data_ov020_0227fc6c.battleStepState++;
        return 0;
    case 2:
        Ov020_BeginEventGroup();
        if (target->destroy != 0 && player != other && gOv020_Battle.savedSlots[1].card.id != 0) {
            switch (attacker->id) {
            case 0x13b1:
            case 0x16cb:
                func_ov020_021de420((((unsigned int)player << 31) & 0x80000000) | 0x1e200000 |
                        ((gOv020_Battle.slot << 16) & 0x1f0000) | (attacker->id & 0xffff),
                        (u16)attacker->packed, 0);
                break;
            }
        }
        if (attacker->destroy != 0 && player != other && gOv020_Battle.savedSlots[0].card.id != 0 &&
                target->id == 0x13b1) {
            func_ov020_021de420((((unsigned int)other << 31) & 0x80000000) | 0x1e200000 |
                    ((gOv020_Battle.otherSlot << 16) & 0x1f0000) | (target->id & 0xffff),
                    (u16)target->packed, 0);
        }
        for (i = 0; i < 2; i++) {
            func_ov020_021dacb4(&gOv020_BattleDamage[i]);
        }
        Ov020_EndEventGroup();
        data_ov020_0227fc6c.battleStepState++;
        return 0;
    case 3:
        func_ov020_02228494();
        data_ov020_0227fc6c.battleStepState++;
        return 0;
    }
    return 1;
}
