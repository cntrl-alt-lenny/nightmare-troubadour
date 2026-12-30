#include "game/ov020_battle.h"
#include "game/ov020_effect_steps.h"
#include "game/ov020_turn_view.h"

typedef struct {
    int player;
    int slot;
    int unk8;
    int unkC;
    int id;
    u8 pad14[0x1c - 0x14];
    int unk1C;
    u8 pad20[0x28 - 0x20];
} Unk_0227f948;

extern Unk_0227f948 data_ov020_0227f948[];

extern void Ov020_BeginEventGroup(void);
extern void func_ov020_02220e5c(int event, u32 details);
extern void Ov020_EndEventGroup(void);
extern int func_ov020_021c491c(Unk_0227f948 *side);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effectId, int value);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern int func_ov020_021d7084(Ov020Effect *effect, int battleSide);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);
extern void func_ov020_021dcd70(Ov020BattleDamage *damage);
extern int func_ov020_0222a5f4(void);

int func_ov020_0222f978(int player) {
    int other = gOv020_Battle.other;
    Unk_0227f948 *attacker = &data_ov020_0227f948[player];
    Unk_0227f948 *target = &data_ov020_0227f948[1 - player];
    int i;

    switch (data_ov020_0228204c.battleStepState) {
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
                    func_ov020_02220e5c(0xe, event.packed);
                }
            }
            Ov020_EndEventGroup();
        }
        data_ov020_0228204c.battleStepState++;
        return 0;
    case 1:
        if (func_ov020_021c491c(attacker) != 0) {
            switch (attacker->id) {
            case 0x12ac:
                Ov020_QueueRemoveSlotEffect(player, gOv020_Battle.slot, 0x12ac, 1);
                break;
            case 0x13cb:
                if (gOv020_Battle.direct == 0 && data_ov020_0228204c.turnPlayer == player &&
                        data_ov020_0228204c.phase == 3 && target->unk1C == 0) {
                    func_ov020_021ddc08(player, (u16)attacker->id, gOv020_Battle.slot);
                    Ov020_QueueAddSlotEffect(other, gOv020_Battle.otherSlot, (u16)attacker->id, 2, 0);
                }
                break;
            }
        }
        if (gOv020_Battle.direct == 0 && func_ov020_021c491c(target) != 0) {
            switch (target->id) {
            case 0x129a:
                if (target->unk8 == 0 && player != other) {
                    if (target->unk1C != 0) {
                        Ov020Effect request = {0};

                        request.id = target->id;
                        request.player = (u16)other;
                        func_ov020_021d7084(&request, 1);
                    } else {
                        Ov020_DestroySlotBySourceId(other, gOv020_Battle.otherSlot, 0, 0);
                    }
                }
                break;
            }
        }
        data_ov020_0228204c.battleStepState++;
        return 0;
    case 2:
        Ov020_BeginEventGroup();
        if (target->unk1C != 0 && player != other && gOv020_Battle.savedSlots[1].card.id != 0) {
            switch (attacker->id) {
            case 0x13b1:
            case 0x16cb:
                func_ov020_021e04ec(((player << 31) & 0x80000000) | 0x1e200000 |
                        ((gOv020_Battle.slot << 16) & 0x1f0000) | (attacker->id & 0xffff),
                        (u16)attacker->unkC, 0);
                break;
            }
        }
        if (attacker->unk1C != 0 && player != other && gOv020_Battle.savedSlots[0].card.id != 0 &&
                target->id == 0x13b1) {
            func_ov020_021e04ec(((other << 31) & 0x80000000) | 0x1e200000 |
                    ((gOv020_Battle.otherSlot << 16) & 0x1f0000) | (target->id & 0xffff),
                    (u16)target->unkC, 0);
        }
        for (i = 0; i < 2; i++) {
            func_ov020_021dcd70(&gOv020_BattleDamage[i]);
        }
        Ov020_EndEventGroup();
        data_ov020_0228204c.battleStepState++;
        return 0;
    case 3:
        func_ov020_0222a5f4();
        data_ov020_0228204c.battleStepState++;
        return 0;
    }
    return 1;
}
