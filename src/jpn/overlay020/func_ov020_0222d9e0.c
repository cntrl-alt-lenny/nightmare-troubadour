#include "../game/ov020_effect_steps.h"
#include "../game/ov020_events.h"
#include "../game/ov020_battle.h"
#include "../game/ov020_turn_view.h"

typedef union {
    u32 raw;
    struct { u16 unk0, unk2; };
} BattleDetails;

#define EFFECT_ACTIVE(p, s) \
    (~((Ov020_GetSlot(p, s)->flags >> 1) & 1) & \
     (Ov020_GetSlot(p, s)->faceUp & ~((Ov020_GetSlot(p, s)->flags >> 5) & 1)))

extern Ov020BattleWord data_ov020_0227d2dc[];
extern Ov020BattleWord data_ov020_0227d2e0[];
extern Ov020BattleWord data_ov020_0227d2e4[];

extern int func_ov020_02230744(void);
extern void Ov020_RefreshBattleStats(int apply);
extern int func_ov020_021c41d4(int a, int b, int c);
extern void func_ov020_021db984(int player, u16 a, int b);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void func_ov020_0221ea74(int event, u32 details);
extern void Ov020_CalculateLiveBattleDamage(int apply);

int func_ov020_0222d9e0(int player) {
    int other = gOv020_Battle.other;
    Ov020BattleCard *attacker = &data_ov020_0227d2c8[player];
    Ov020BattleCard *target = &data_ov020_0227d2c8[1 - player];

    switch (data_ov020_0227f9cc.battleStepState) {
    case 0:
        if (func_ov020_02230744()) {
            data_ov020_0227f9cc.battleStep = 11;
            data_ov020_0227f9cc.battleStepState = 0;
            return 0;
        }
        Ov020_RefreshBattleStats(0);
        if (EFFECT_ACTIVE(player, gOv020_Battle.slot)) {
            switch (attacker->id) {
            case 0x1184:
                if (gOv020_Battle.direct == 0 &&
                        func_ov020_021c41d4(other, gOv020_Battle.otherSlot, 6)) {
                    func_ov020_021db984(player, (u16)attacker->id, gOv020_Battle.slot);
                    Ov020_QueueAddSlotEffect(player, gOv020_Battle.slot, (u16)attacker->id, 4, 0);
                }
                break;
            case 0x1397:
                if (gOv020_Battle.direct == 0 &&
                        func_ov020_021c41d4(other, gOv020_Battle.otherSlot, 2)) {
                    func_ov020_021db984(player, (u16)attacker->id, gOv020_Battle.slot);
                    Ov020_QueueAddSlotEffect(player, gOv020_Battle.slot, (u16)attacker->id, 4, 0);
                }
                break;
            case 0x1507:
                if (gOv020_Battle.direct != 0) {
                    func_ov020_021db984(player, (u16)attacker->id, gOv020_Battle.slot);
                    Ov020_QueueAddSlotEffect(player, gOv020_Battle.slot, (u16)attacker->id, 4, 0);
                }
                break;
            case 0x1508:
                if (gOv020_Battle.direct == 0) {
                    func_ov020_021db984(player, (u16)attacker->id, gOv020_Battle.slot);
                    Ov020_QueueAddSlotEffect(player, gOv020_Battle.slot, (u16)attacker->id, 4, 0);
                }
                break;
            case 0x17ed:
                if (gOv020_Battle.direct == 0 &&
                        func_ov020_021c41d4(other, gOv020_Battle.otherSlot, 1)) {
                    func_ov020_021db984(player, (u16)attacker->id, gOv020_Battle.slot);
                    Ov020_QueueAddSlotEffect(player, gOv020_Battle.slot, (u16)attacker->id, 4, 0);
                }
                break;
            case 0x182c:
                if (gOv020_Battle.direct == 0 && player != other) {
                    func_ov020_021db984(player, (u16)attacker->id, gOv020_Battle.slot);
                    Ov020_QueueAddSlotEffect(other, gOv020_Battle.otherSlot, (u16)attacker->id,
                            (u16)(2 | ((u8)((other != data_ov020_0227f9cc.turnPlayer) + 2) << 4)), 0);
                }
                break;
            }
        }
        if (Ov020_SlotHasEffect(player, 11, 0x1512)) {
            Ov020_QueueAddSlotEffect(player, gOv020_Battle.slot, 0x1512, 2, 0);
        }
        data_ov020_0227f9cc.battleStepState++;
        return 0;
    case 1:
        if (gOv020_Battle.direct == 0) {
            if (EFFECT_ACTIVE(other, gOv020_Battle.otherSlot)) {
                switch (target->id) {
                case 0x10c6:
                    if (func_ov020_021c41d4(player, gOv020_Battle.slot, 1)) {
                        func_ov020_021db984(other, (u16)target->id, gOv020_Battle.otherSlot);
                        Ov020_QueueAddSlotEffect(other, gOv020_Battle.otherSlot, (u16)target->id, 4, 0);
                    }
                    break;
                case 0x1397:
                    if (func_ov020_021c41d4(player, gOv020_Battle.slot, 2)) {
                        func_ov020_021db984(other, (u16)target->id, gOv020_Battle.otherSlot);
                        Ov020_QueueAddSlotEffect(other, gOv020_Battle.otherSlot, (u16)target->id, 4, 0);
                    }
                    break;
                case 0x1508:
                    func_ov020_021db984(other, (u16)target->id, gOv020_Battle.otherSlot);
                    Ov020_QueueAddSlotEffect(other, gOv020_Battle.otherSlot, (u16)target->id, 4, 0);
                    break;
                case 0x1621:
                    if (data_ov020_0227f9cc.turnPlayer != other) {
                        func_ov020_021db984(other, (u16)target->id, gOv020_Battle.otherSlot);
                        Ov020_QueueAddSlotEffect(player, gOv020_Battle.slot, (u16)target->id, 4, 0);
                    }
                    break;
                case 0x1749:
                    if (Ov020_GetSlot(other, gOv020_Battle.otherSlot)->battlePosition != 0) {
                        Ov020_QueueAddSlotEffect(player, gOv020_Battle.slot, (u16)target->id, 1, 0);
                    }
                    break;
                case 0x17ed:
                    if (func_ov020_021c41d4(player, gOv020_Battle.slot, 1)) {
                        func_ov020_021db984(other, (u16)target->id, gOv020_Battle.otherSlot);
                        Ov020_QueueAddSlotEffect(other, gOv020_Battle.otherSlot, (u16)target->id, 4, 0);
                    }
                    break;
                case 0x182c:
                    if (player != other) {
                        func_ov020_021db984(other, (u16)target->id, gOv020_Battle.otherSlot);
                        Ov020_QueueAddSlotEffect(player, gOv020_Battle.slot, (u16)target->id,
                                (u16)(2 | ((u8)((player != data_ov020_0227f9cc.turnPlayer) + 2) << 4)), 0);
                    }
                    break;
                }
            }
            if (Ov020_SlotHasEffect(player, 11, 0x1512)) {
                Ov020_QueueAddSlotEffect(other, gOv020_Battle.otherSlot, 0x1512, 2, 0);
            }
        }
        if (gOv020_Battle.direct == 0 && target->id == 0x129a && target->mode == 0 &&
                player != other) {
            func_ov020_021de258((((unsigned int)other << 31) & 0x80000000) | 0x200000 |
                    ((gOv020_Battle.otherSlot << 16) & 0x1f0000) | (target->id & 0xffff),
                    (u16)(Ov020_GetSlot(other, gOv020_Battle.otherSlot)->card.player +
                          Ov020_GetSlot(other, gOv020_Battle.otherSlot)->card.index * 2), 0);
        }
        data_ov020_0227f9cc.battleStepState++;
        return 0;
    case 2:
        if (func_ov020_02230744()) {
            data_ov020_0227f9cc.battleStep = 11;
            data_ov020_0227f9cc.battleStepState = 0;
            return 0;
        }
        Ov020_QueueCommand((gOv020_Battle.player ? 0x8000 : 0) | 0x15,
                gOv020_Battle.sides[0].id, gOv020_Battle.sides[1].id, 0);
        Ov020_RefreshBattleStats(1);
        if (gOv020_Battle.shortRoute == 0) {
            BattleDetails details;

            details.unk0 = data_ov020_0227d2dc[player].value;
            details.unk2 = data_ov020_0227d2d0[1 - player].value != 0
                ? data_ov020_0227d2e0[1 - player].value : data_ov020_0227d2dc[1 - player].value;
            func_ov020_0221ea74(13, details.raw);
        }
        data_ov020_0227f9cc.battleStepState++;
        return 0;
    case 3:
        if (func_ov020_02230744()) {
            data_ov020_0227f9cc.battleStep = 11;
            data_ov020_0227f9cc.battleStepState = 0;
            return 0;
        }
        Ov020_RefreshBattleStats(0);
        data_ov020_0227f9cc.battleStepState++;
        return 0;
    case 4:
        Ov020_CalculateLiveBattleDamage(1);
        data_ov020_0227f9cc.battleStepState++;
        return 0;
    case 5: {
        u16 amounts[2];
        int i;
        int j;
        int damaged;
        int otherDamaged;

        for (i = 0; i < 2; i++) {
            amounts[i] = 0;
            for (j = 0; j < 2; j++) {
                if (gOv020_Battle.damage[j].target == gOv020_Battle.sides[i].player &&
                        gOv020_Battle.damage[j].targetSlot == gOv020_Battle.sides[i].slot &&
                        gOv020_Battle.damage[j].amount != 0) {
                    amounts[i] = gOv020_Battle.damage[j].amount > 0xffff
                        ? 0xffff : gOv020_Battle.damage[j].amount;
                }
            }
        }
        otherDamaged = amounts[1] != 0;
        damaged = amounts[0] != 0;
        Ov020_QueueCommand((gOv020_Battle.player ? 0x8000 : 0) | 0x16, amounts[0], amounts[1],
                (u8)((gOv020_Battle.sides[0].mode & 1) |
                     ((gOv020_Battle.sides[0].destroy & 1) << 1) |
                     (damaged << 2)) |
                ((u8)((gOv020_Battle.sides[1].mode & 1) |
                      ((gOv020_Battle.sides[1].destroy & 1) << 1) |
                      (otherDamaged << 2)) << 8));
        data_ov020_0227f9cc.battleStepState++;
        return 0;
    }
    case 6:
        if (data_ov020_0227d2e4[gOv020_Battle.player].value != 0) {
            Ov020_QueueCommand((gOv020_Battle.player ? 0x8000 : 0) | 0x20, gOv020_Battle.slot, 0, 0);
        }
        if (data_ov020_0227d2e4[1 - gOv020_Battle.player].value != 0) {
            Ov020_QueueCommand((gOv020_Battle.other ? 0x8000 : 0) | 0x20,
                    gOv020_Battle.otherSlot, 1, 0);
        }
        return 1;
    }
    return 1;
}
