#include "../game/ov020_card_tables.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_turn_view.h"

extern int func_ov020_0224f908(int player, const CardFunctionEntry *rule);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern int func_ov020_021b7d04(int index);
extern void func_ov020_02229bec(int player, int card);
extern int func_ov020_021b7d8c(void);
extern int Ov020_CountSpellsAndTrapsWithFilters(int player, int countFaceUp, int countFaceDown, int includeFieldZone);
extern int Ov020_CountMonsters(int player);
extern int Ov020_CountMonstersWithFilters(int player, int faceUpOnly, int attackOnly);
extern int Ov020_CountActiveCards(int id);
extern int func_ov020_021c06ec(int player, int slot);
extern int func_ov020_021c0610(int player, int slot);
extern int Ov020_AiCompareBoards(int player);
extern int Ov020_CountSpellsAndTraps(int player);
extern void func_ov020_02229f38(int player, int slot, int index, int action);

static inline int CountTargets(int player, int slot, int id, int opponent) {
    Ov020Effect effect = {0};

    effect.id = id;
    effect.player = player;
    effect.slot = slot;
    effect.copy = (u16)(Ov020_GetSlot(player, slot)->card.player
            + Ov020_GetSlot(player, slot)->card.index * 2);
    effect.category = 1;
    return Ov020_CountFittingSlotsOf(&effect, opponent);
}

int func_ov020_0224ec14(int player) {
    int slot;
    const CardFunctionEntry *rule;

    for (slot = 0, rule = gOv020_AiCardRules;
            slot < sizeof(gOv020_AiCardRules) / sizeof(gOv020_AiCardRules[0]);
            slot++, rule++) {
        if (func_ov020_0224f908(player, rule) != 0) {
            return 1;
        }
    }
    if (Ov020_CountListableCards(player, 0xfffe, 13) != 0) {
        while (func_ov020_021b7d8c() > 0) {
            func_ov020_02229bec(player, func_ov020_021b7d04(0));
            return 1;
        }
    }
    if (Ov020_CountListableCards(player, 0xfffe, 12) != 0) {
        for (slot = 0; slot < func_ov020_021b7d8c(); slot++) {
            int useCard;
            int card = func_ov020_021b7d04(slot);

            useCard = 1;
            switch (card) {
            case 0x15b1:
                if (Ov020_CountSpellsAndTrapsWithFilters(1 - player, 1, 0, 1) <= 0) {
                    useCard = 0;
                }
                break;
            case 0x15f9:
                if (Ov020_CountSpellsAndTrapsWithFilters(1 - player, 0, 1, 1) <= 0) {
                    useCard = 0;
                }
                break;
            case 0x15fa:
                if (Ov020_CountMonsters(1 - player)
                        - Ov020_CountMonstersWithFilters(1 - player, 1, 0) <= 0) {
                    useCard = 0;
                }
                break;
            }
            if (useCard) {
                func_ov020_02229bec(player, card);
                return 1;
            }
        }
    }
    if (Ov020_CountActiveCards(0x166c) != 0) {
        return 0;
    }
    for (slot = 0; slot <= 4; slot++) {
        int id = Ov020_GetSlot(player, slot)->card.id;

        if (func_ov020_021c06ec(player, slot) == 0) {
            continue;
        }
        if (func_ov020_021c0610(player, slot) != 0) {
            int useEffect = 0;

            switch (id) {
            case 0x11d8:
            case 0x12a1:
            case 0x16fa:
                useEffect = 1;
                break;
            case 0xffa:
            case 0x1086:
            case 0x119b:
            case 0x11c3:
            case 0x1200:
            case 0x1227:
            case 0x13ab:
            case 0x13b0:
            case 0x1413:
            case 0x152a:
            case 0x152b:
            case 0x152e:
            case 0x179a:
                useEffect = CountTargets(player, slot, id, 1 - player) > 0;
                break;
            case 0x1331:
            case 0x1369:
                useEffect = Ov020_AiCompareBoards(player) < 0;
                break;
            case 0x11f5:
                useEffect = gOv020_Duel.players[player & 1].handCount < 5;
                break;
            case 0x11f0:
            case 0x1489:
                useEffect = Ov020_CountSpellsAndTraps(1 - player) > 1;
                break;
            }
            if (useEffect) {
                data_ov020_0227fc6c.selectionPlayer = player;
                data_ov020_0227fc6c.actionRunning = 1;
                func_ov020_02229f38(player, slot, 0, 5);
                return 1;
            }
        } else if (Ov020_GetSlot(player, slot)->battlePosition != 0) {
            int useEffect = 0;

            switch (id) {
            case 0x1005:
                useEffect = CountTargets(player, slot, id, 1 - player) > 0;
                break;
            }
            if (useEffect) {
                data_ov020_0227fc6c.selectionPlayer = player;
                data_ov020_0227fc6c.actionRunning = 1;
                func_ov020_02229f38(player, slot, 0, 8);
                return 1;
            }
        } else {
            int useEffect = 0;

            switch (id) {
            case 0x101e:
                useEffect = CountTargets(player, slot, id, 1 - player) > 0;
                break;
            }
            if (useEffect) {
                data_ov020_0227fc6c.selectionPlayer = player;
                data_ov020_0227fc6c.actionRunning = 1;
                func_ov020_02229f38(player, slot, 0, 9);
                return 1;
            }
        }
    }
    return 0;
}
