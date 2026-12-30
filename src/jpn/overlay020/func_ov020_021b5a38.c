#include "../game/ov020_field.h"
#include "../game/ov020_duel_info.h"
#include "../game/ov020_slot_effects.h"
#include "../game/ov020_slot_stats.h"
#include "../game/ov020_leave_field.h"
#include "../game/ov020_records.h"
#include "../game/ov020_core.h"

#include "../game/ov020_battle.h"

extern void func_ov020_02245dec(int player, int slot, Ov020CardStats *stats);
extern int func_ov020_021c4a50(int a, int b);
extern void func_ov020_021db984(int player, u16 a, int b);
extern int func_ov020_021bac48(int player, int slot, int sourceId);
extern int func_ov020_021b9f14(int player, int slot, int effectId);
extern int func_ov020_021bac78(int player, int slot, int sourceId);

void func_ov020_021b5a38(int apply, int cached) {
    int player = gOv020_Battle.player;
    int other = gOv020_Battle.other;
    Ov020BattleCard *attacker = &data_ov020_0227d2c8[player];
    Ov020BattleCard *target = &data_ov020_0227d2c8[1 - player];
    Ov020CardStats stats[2];
    int i;

    for (i = 0; i < 2; i++) {
        int p = i == player ? gOv020_Battle.player : gOv020_Battle.other;
        int slot = i == player ? gOv020_Battle.slot : gOv020_Battle.otherSlot;
        Ov020BattleCard *card = &data_ov020_0227d2c8[i];

        if (cached) {
            func_ov020_02245dec(p, slot, &stats[i]);
        } else {
            Ov020_ComputeCardStats(p, slot, &stats[i]);
        }
        card->player = p;
        card->slot = slot;
        card->mode = Ov020_GetSlot(p, slot)->battlePosition;
        card->packed = Ov020_GetSlot(p, slot)->card.player + Ov020_GetSlot(p, slot)->card.index * 2;
        card->id = stats[i].id;
        card->atk = 0;
        card->def = 0;
        card->destroy = 0;
        card->unk20 = 0;
        card->unk24 = 0;
        gOv020_Battle.damage[i].amount = 0;
    }

    if (gOv020_Battle.direct) {
        target->id = 0;
        target->atk = 0;
        target->def = 0;
    }

    {
        int atk = 0;
        int def = 0;
        int halves = func_ov020_021bada8(player, gOv020_Battle.slot, 0x1381);
        unsigned index;

        if (EFFECT_ACTIVE(Ov020_GetSlot(player, gOv020_Battle.slot)->faceUp,
                          Ov020_GetSlot(player, gOv020_Battle.slot)->flags)) {
            switch (attacker->id) {
            case 0x13a7:
                if (cached && gOv020_Duel.players[player & 1].lifePoints > 2000) {
                    atk += 3000;
                }
                break;
            case 0x13aa:
                if (!gOv020_Battle.direct && func_ov020_021c4a50(other, gOv020_Battle.otherSlot) == 15) {
                    atk += 2000;
                    def += 2000;
                    if (apply) {
                        func_ov020_021db984(player, attacker->id, gOv020_Battle.slot);
                    }
                }
                break;
            case 0x14cc:
                if (!gOv020_Battle.direct && func_ov020_021c4a50(other, gOv020_Battle.otherSlot) ==
                        Ov020_GetSlot(player, gOv020_Battle.slot)->counter) {
                    atk += 1000;
                    if (apply) {
                        func_ov020_021db984(player, attacker->id, gOv020_Battle.slot);
                    }
                }
                break;
            }
        }

        if (Ov020_SlotHasEffect(player, 11, 0x1846)) {
            atk += func_ov020_021bac48(player, gOv020_Battle.slot, 0x1846) * 1500;
        }
        index = Ov020_GetSlot(player, gOv020_Battle.slot)->chain;
        while (index) {
            Ov020Node *node = &data_ov020_0227fb74[index];
            index = node->next;
            switch (node->effectId) {
            case 0x1119:
                if (node->kind == 4) {
                    stats[player].attack = 0;
                    atk = 0;
                }
                break;
            case 0x13a7:
                if (node->value == 1) {
                    atk += 3000;
                }
                break;
            }
        }

        if (Ov020_SlotHasEffect(0, 11, 0x1257)) {
            atk = -atk;
            def = -def;
        }
        for (i = 0; i < halves; i++) {
            atk = (atk + 1) >> 1;
            def = (def + 1) >> 1;
        }
        stats[player].attack += atk;
        stats[player].defense += def;
    }

    if (!gOv020_Battle.direct) {
        int atk = 0;
        int def = 0;
        int halves = func_ov020_021bada8(other, gOv020_Battle.otherSlot, 0x1381);
        int sign = Ov020_SlotHasEffect(0, 11, 0x1257) ? -1 : 1;
        int equips, attackerHalves, targetHalves, bonus, count;

        if (EFFECT_ACTIVE(Ov020_GetSlot(other, gOv020_Battle.otherSlot)->faceUp,
                          Ov020_GetSlot(other, gOv020_Battle.otherSlot)->flags)) {
            switch (target->id) {
            case 0x13a7:
                if (cached && gOv020_Duel.players[other & 1].lifePoints > 2000) {
                    atk += 3000;
                }
                if (Ov020_SlotHasEffectValue(other, gOv020_Battle.otherSlot, 0x13a7, 1)) {
                    atk += 3000;
                }
                break;
            case 0x13aa:
                if (func_ov020_021c4a50(player, gOv020_Battle.slot) == 15) {
                    atk += 2000;
                    def += 2000;
                    if (apply) {
                        func_ov020_021db984(other, target->id, gOv020_Battle.otherSlot);
                    }
                }
                break;
            case 0x14cc:
                if (func_ov020_021c4a50(player, gOv020_Battle.slot) ==
                        Ov020_GetSlot(other, gOv020_Battle.otherSlot)->counter) {
                    atk += 1000;
                    if (apply) {
                        func_ov020_021db984(other, target->id, gOv020_Battle.otherSlot);
                    }
                }
                break;
            }
        }
        atk += func_ov020_021b9f14(other, gOv020_Battle.otherSlot, 0x1853);
        for (i = 0; i < halves; i++) {
            atk = (atk + 1) >> 1;
            def = (def + 1) >> 1;
        }
        stats[1 - player].attack += sign * atk;
        stats[1 - player].defense += sign * def;

        equips = func_ov020_021bac78(player, gOv020_Battle.slot, 0x1238);
        attackerHalves = func_ov020_021bada8(player, gOv020_Battle.slot, 0x1381);
        targetHalves = func_ov020_021bada8(other, gOv020_Battle.otherSlot, 0x1381);
        bonus = equips * ((stats[1 - player].attack + 1) >> 1);
        for (i = 0; i < attackerHalves; i++) {
            bonus = (bonus + 1) >> 1;
        }
        stats[player].attack += bonus;
        if (apply) {
            unsigned index = Ov020_GetSlot(player, gOv020_Battle.slot)->chain;
            while (index) {
                Ov020Node *node = &data_ov020_0227fb74[index];
                index = node->next;
                if (node->kind == 10) {
                    int sourcePlayer = node->source & 0xff;
                    int sourceSlot = (node->source >> 8) & 0xff;
                    if (Ov020_IsCardActiveAt(sourcePlayer, sourceSlot, 0x1238)) {
                        func_ov020_021db984(sourcePlayer, Ov020_GetSlot(sourcePlayer, sourceSlot)->card.id, sourceSlot);
                    }
                }
            }
        }

        count = func_ov020_021bac78(other, gOv020_Battle.otherSlot, 0x159e);
        if (count) {
            if (stats[1 - player].attack > 1000) {
                if (apply) {
                    Ov020_DestroyMatchingEquips(other, gOv020_Battle.otherSlot, 0x159e, 1);
                }
            } else if ((attacker->mode ? stats[player].defense : stats[player].attack) >= 2500) {
                if (count > 1 && apply) {
                    Ov020_DestroyMatchingEquips(other, gOv020_Battle.otherSlot, 0x159e, 0);
                }
                bonus = 2500;
                for (i = 0; i < targetHalves; i++) {
                    bonus = (bonus + 1) >> 1;
                }
                stats[1 - player].attack += sign * bonus;
                bonus = ((bonus + 1) >> 1) * equips;
                for (i = 0; i < attackerHalves; i++) {
                    bonus = (bonus + 1) >> 1;
                }
                stats[player].attack += sign * bonus;
            }
        }

        count = func_ov020_021bac78(player, gOv020_Battle.slot, 0x159e);
        if (count) {
            if (stats[player].attack > 1000) {
                if (apply) {
                    Ov020_DestroyMatchingEquips(player, gOv020_Battle.slot, 0x159e, 1);
                }
            } else if ((target->mode ? stats[1 - player].defense : stats[1 - player].attack) >= 2500) {
                if (count > 1 && apply) {
                    Ov020_DestroyMatchingEquips(player, gOv020_Battle.slot, 0x159e, 0);
                }
                bonus = 2500;
                for (i = 0; i < attackerHalves; i++) {
                    bonus = (bonus + 1) >> 1;
                }
                stats[player].attack += sign * bonus;
            }
        }
    }

    if (stats[player].attack >= 1300) {
        Ov020_DestroyMatchingEquips(player, gOv020_Battle.slot, 0x150a, 1);
    }
    if (!gOv020_Battle.direct && stats[1 - player].attack >= 1300) {
        Ov020_DestroyMatchingEquips(other, gOv020_Battle.otherSlot, 0x150a, 1);
    }
    for (i = 0; i < 2; i++) {
        gOv020_Battle.sides[i].atk = stats[i].attack < 0 ? 0 : stats[i].attack;
        gOv020_Battle.sides[i].def = stats[i].defense < 0 ? 0 : stats[i].defense;
        if (!cached && gOv020_DuelInfo.localPlayer == gOv020_Battle.sides[i].player) {
            Ov020_UpdateDuelRecordMax(0, stats[i].attack);
        }
    }
}
