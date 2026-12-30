#include "game/ov020_field.h"
#include "game/ov020_duel_info.h"
#include "game/ov020_slot_effects.h"
#include "game/ov020_slot_stats.h"
#include "game/ov020_leave_field.h"
#include "game/ov020_records.h"
#include "game/ov020_core.h"

typedef struct {
    int player;
    int slot;
    int mode;
    int copy;
    u32 id;
    u32 atk;
    u32 def;
    int destroy;
    int unk20;
    int unk24;
} Unk_0227f948;

typedef struct {
    u32 amount;
    int source;
    int slot;
    int target;
    int targetSlot;
} Unk_0227f998;

typedef struct {
    int player;
    int other;
    int direct;
    u8 padC[0x1c - 0xc];
    int slot;
    int otherSlot;
    int unk24;
    Unk_0227f948 sides[2];
    Unk_0227f998 damage[2];
} Ov020Battle;

extern Ov020Battle gOv020_Battle;
extern Unk_0227f948 data_ov020_0227f948[];

extern void func_ov020_022481d4(int player, int slot, int *stats);
extern int func_ov020_021c6c50(int a, int b);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern int func_ov020_021bce40(int player, int slot, int sourceId);
extern int func_ov020_021bc10c(int player, int slot, int effectId);
extern int func_ov020_021bce70(int player, int slot, int sourceId);

void func_ov020_021b7bd8(int apply, int cached) {
    int player = gOv020_Battle.player;
    int other = gOv020_Battle.other;
    Unk_0227f948 *attacker = &data_ov020_0227f948[player];
    Unk_0227f948 *target = &data_ov020_0227f948[1 - player];
    int stats[2][6];
    int i;

    for (i = 0; i < 2; i++) {
        int p = i == player ? gOv020_Battle.player : gOv020_Battle.other;
        int slot = i == player ? gOv020_Battle.slot : gOv020_Battle.otherSlot;
        Unk_0227f948 *card = &data_ov020_0227f948[i];

        if (cached) {
            func_ov020_022481d4(p, slot, stats[i]);
        } else {
            Ov020_ComputeCardStats(p, slot, (Ov020CardStats *)stats[i]);
        }
        card->player = p;
        card->slot = slot;
        card->mode = Ov020_GetSlot(p, slot)->battlePosition;
        card->copy = Ov020_GetSlot(p, slot)->card.player + Ov020_GetSlot(p, slot)->card.index * 2;
        card->id = stats[i][0];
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
        int halves = func_ov020_021bcfa0(player, gOv020_Battle.slot, 0x1381);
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
                if (!gOv020_Battle.direct && func_ov020_021c6c50(other, gOv020_Battle.otherSlot) == 15) {
                    atk += 2000;
                    def += 2000;
                    if (apply) {
                        func_ov020_021ddc08(player, attacker->id, gOv020_Battle.slot);
                    }
                }
                break;
            case 0x14cc:
                if (!gOv020_Battle.direct && func_ov020_021c6c50(other, gOv020_Battle.otherSlot) ==
                        Ov020_GetSlot(player, gOv020_Battle.slot)->counter) {
                    atk += 1000;
                    if (apply) {
                        func_ov020_021ddc08(player, attacker->id, gOv020_Battle.slot);
                    }
                }
                break;
            }
        }

        if (Ov020_SlotHasEffect(player, 11, 0x1846)) {
            atk += func_ov020_021bce40(player, gOv020_Battle.slot, 0x1846) * 1500;
        }
        index = Ov020_GetSlot(player, gOv020_Battle.slot)->chain;
        while (index) {
            Ov020Node *node = &data_ov020_022821f4[index];
            index = node->next;
            switch (node->effectId) {
            case 0x1119:
                if (node->kind == 4) {
                    stats[player][4] = 0;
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
        stats[player][4] += atk;
        stats[player][5] += def;
    }

    if (!gOv020_Battle.direct) {
        int atk = 0;
        int def = 0;
        int halves = func_ov020_021bcfa0(other, gOv020_Battle.otherSlot, 0x1381);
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
                if (func_ov020_021c6c50(player, gOv020_Battle.slot) == 15) {
                    atk += 2000;
                    def += 2000;
                    if (apply) {
                        func_ov020_021ddc08(other, target->id, gOv020_Battle.otherSlot);
                    }
                }
                break;
            case 0x14cc:
                if (func_ov020_021c6c50(player, gOv020_Battle.slot) ==
                        Ov020_GetSlot(other, gOv020_Battle.otherSlot)->counter) {
                    atk += 1000;
                    if (apply) {
                        func_ov020_021ddc08(other, target->id, gOv020_Battle.otherSlot);
                    }
                }
                break;
            }
        }
        atk += func_ov020_021bc10c(other, gOv020_Battle.otherSlot, 0x1853);
        for (i = 0; i < halves; i++) {
            atk = (atk + 1) >> 1;
            def = (def + 1) >> 1;
        }
        stats[1 - player][4] += sign * atk;
        stats[1 - player][5] += sign * def;

        equips = func_ov020_021bce70(player, gOv020_Battle.slot, 0x1238);
        attackerHalves = func_ov020_021bcfa0(player, gOv020_Battle.slot, 0x1381);
        targetHalves = func_ov020_021bcfa0(other, gOv020_Battle.otherSlot, 0x1381);
        bonus = equips * ((stats[1 - player][4] + 1) >> 1);
        for (i = 0; i < attackerHalves; i++) {
            bonus = (bonus + 1) >> 1;
        }
        stats[player][4] += bonus;
        if (apply) {
            unsigned index = Ov020_GetSlot(player, gOv020_Battle.slot)->chain;
            while (index) {
                Ov020Node *node = &data_ov020_022821f4[index];
                index = node->next;
                if (node->kind == 10) {
                    int sourcePlayer = node->source & 0xff;
                    int sourceSlot = (node->source >> 8) & 0xff;
                    if (Ov020_IsCardActiveAt(sourcePlayer, sourceSlot, 0x1238)) {
                        func_ov020_021ddc08(sourcePlayer, Ov020_GetSlot(sourcePlayer, sourceSlot)->card.id, sourceSlot);
                    }
                }
            }
        }

        count = func_ov020_021bce70(other, gOv020_Battle.otherSlot, 0x159e);
        if (count) {
            if (stats[1 - player][4] > 1000) {
                if (apply) {
                    Ov020_DestroyMatchingEquips(other, gOv020_Battle.otherSlot, 0x159e, 1);
                }
            } else if ((attacker->mode ? stats[player][5] : stats[player][4]) >= 2500) {
                if (count > 1 && apply) {
                    Ov020_DestroyMatchingEquips(other, gOv020_Battle.otherSlot, 0x159e, 0);
                }
                bonus = 2500;
                for (i = 0; i < targetHalves; i++) {
                    bonus = (bonus + 1) >> 1;
                }
                stats[1 - player][4] += sign * bonus;
                bonus = ((bonus + 1) >> 1) * equips;
                for (i = 0; i < attackerHalves; i++) {
                    bonus = (bonus + 1) >> 1;
                }
                stats[player][4] += sign * bonus;
            }
        }

        count = func_ov020_021bce70(player, gOv020_Battle.slot, 0x159e);
        if (count) {
            if (stats[player][4] > 1000) {
                if (apply) {
                    Ov020_DestroyMatchingEquips(player, gOv020_Battle.slot, 0x159e, 1);
                }
            } else if ((target->mode ? stats[1 - player][5] : stats[1 - player][4]) >= 2500) {
                if (count > 1 && apply) {
                    Ov020_DestroyMatchingEquips(player, gOv020_Battle.slot, 0x159e, 0);
                }
                bonus = 2500;
                for (i = 0; i < attackerHalves; i++) {
                    bonus = (bonus + 1) >> 1;
                }
                stats[player][4] += sign * bonus;
            }
        }
    }

    if (stats[player][4] >= 1300) {
        Ov020_DestroyMatchingEquips(player, gOv020_Battle.slot, 0x150a, 1);
    }
    if (!gOv020_Battle.direct && stats[1 - player][4] >= 1300) {
        Ov020_DestroyMatchingEquips(other, gOv020_Battle.otherSlot, 0x150a, 1);
    }
    for (i = 0; i < 2; i++) {
        gOv020_Battle.sides[i].atk = stats[i][4] < 0 ? 0 : stats[i][4];
        gOv020_Battle.sides[i].def = stats[i][5] < 0 ? 0 : stats[i][5];
        if (!cached && gOv020_DuelInfo.localPlayer == gOv020_Battle.sides[i].player) {
            Ov020_UpdateDuelRecordMax(0, stats[i][4]);
        }
    }
}
