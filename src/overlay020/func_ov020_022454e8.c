#include "game/ov020_list.h"
#include "game/ov020_list_entries.h"
#include "game/ov020_player.h"
#include "game/ov020_turn_view.h"
#include "game/ov020_shared.h"
#include "game/ov020_core.h"

typedef Ov020Player UnkPlayer;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

extern Ov020_0227f858 data_ov020_0227f858;
extern u16 data_ov020_0227e700[18];
extern UnkCount gOv020_HandCounts[];
extern UnkPlayer gOv020_Duel[];

extern int func_ov020_02244818(int player, int cardId);
extern int Ov020_AiFindUnselectedCardById(int cardId);
extern int Ov020_AiPickRandomListCardExceptId(u32 excludedId);
extern int Ov020_AiFindUnselectedCardByOwnerAndId(u32 owner, u32 cardId);
extern int Ov020_CountMonsters(int player);
extern int Ov020_AiIsListCardSelected(int index);
extern int Card_GetAttack(int id);
extern int Card_GetDefence(int id);
extern int Ov020_CountActiveCards(int id);
extern unsigned int Ov020_Random(unsigned int upperBound);
extern u32 Card_GetIcon(int id);
extern int Ov020_AiHasCardInHandOrField(int player, int cardId);
extern int func_ov020_022463dc(int effectId, int index);

int func_ov020_022454e8(int player, int card, int filter) {
    int i;
    int index;
    int count = gOv020_CardList.count;

    if (count == 0) {
        return -1;
    }
    if (func_ov020_02244818(player, 0xfbb)) {
        if (func_ov020_02244818(player, 0x1645) && (card == 0x1315 || card == 0x1342)) {
            index = Ov020_AiFindUnselectedCardById(0xfb7);
            if (index >= 0) {
                return index;
            }
            index = Ov020_AiFindUnselectedCardById(0xfb8);
            if (index >= 0) {
                return index;
            }
            index = Ov020_AiFindUnselectedCardById(0xfb9);
            if (index >= 0) {
                return index;
            }
            index = Ov020_AiFindUnselectedCardById(0xfba);
            if (index >= 0) {
                return index;
            }
            index = Ov020_AiFindUnselectedCardById(0xfbb);
            if (index >= 0) {
                return index;
            }
        }
        switch (card) {
        case 0xfd6:
        case 0x11e4:
        case 0x1359:
            index = Ov020_AiFindUnselectedCardById(0xfb7);
            if (index >= 0) {
                return index;
            }
            index = Ov020_AiFindUnselectedCardById(0xfb8);
            if (index >= 0) {
                return index;
            }
            index = Ov020_AiFindUnselectedCardById(0xfb9);
            if (index >= 0) {
                return index;
            }
            index = Ov020_AiFindUnselectedCardById(0xfba);
            if (index >= 0) {
                return index;
            }
            index = Ov020_AiFindUnselectedCardById(0xfbb);
            if (index >= 0) {
                return index;
            }
            break;
        case 0x132f:
            index = Ov020_AiFindUnselectedCardById(0xfb8);
            if (index >= 0) {
                return index;
            }
            index = Ov020_AiFindUnselectedCardById(0xfb9);
            if (index >= 0) {
                return index;
            }
            index = Ov020_AiFindUnselectedCardById(0xfba);
            if (index >= 0) {
                return index;
            }
            return Ov020_AiPickRandomListCardExceptId(0xfbb);
        case 0x12ea:
        case 0x133b:
        case 0x1366:
        case 0x137d:
            index = Ov020_AiFindUnselectedCardByOwnerAndId(player, 0xfd6);
            if (index >= 0) {
                return index;
            }
            index = Ov020_AiFindUnselectedCardByOwnerAndId(player, 0x11e4);
            if (index >= 0) {
                return index;
            }
            break;
        case 0x1315:
        case 0x1342:
            index = Ov020_AiFindUnselectedCardByOwnerAndId(player, 0xfd6);
            if (index >= 0) {
                return index;
            }
            index = Ov020_AiFindUnselectedCardByOwnerAndId(player, 0x11e4);
            if (index >= 0) {
                return index;
            }
            return Ov020_AiPickRandomListCardExceptId(0xfbb);
        }
    }

    switch (card) {
    case 0x12ea:
    case 0x1366:
    case 0x137d:
        if (data_ov020_0228204c.turnPlayer == player && data_ov020_0228204c.phase <= 3 &&
            Ov020_CountMonsters(1 - player) == 0) {
            index = Ov020_AiFindUnselectedCardByOwnerAndId(player, 0x1388);
            if (index >= 0) {
                return index;
            }
        }
        break;
    case 0x1365:
        index = Ov020_AiFindUnselectedCardByOwnerAndId(player, 0x11d8);
        if (index >= 0) {
            return index;
        }
        index = Ov020_AiFindUnselectedCardByOwnerAndId(player, 0xfd6);
        if (index >= 0) {
            return index;
        }
        index = Ov020_AiFindUnselectedCardByOwnerAndId(player, 0x11e4);
        if (index >= 0) {
            return index;
        }
        index = Ov020_AiFindUnselectedCardByOwnerAndId(player, 0x1331);
        if (index >= 0) {
            return index;
        }
        break;
    case 0x1379:
        for (i = count - 1; i >= 0; i--) {
            if (!Ov020_AiIsListCardSelected(i) &&
                data_ov020_0227f858.unk10 == gOv020_CardListCards[i].player + (gOv020_CardListCards[i].index << 1)) {
                return i;
            }
        }
        /* fall through */
    case 0x100c:
    case 0x1152:
    case 0x1638: {
        u32 j;
        for (j = 0; j < 18; j++) {
            for (i = 0; i < count; i++) {
                if (!Ov020_AiIsListCardSelected(i) && gOv020_CardListCards[i].id == data_ov020_0227e700[j]) {
                    return i;
                }
            }
        }
        break;
    }
    case 0x1466:
    case 0x1483:
    case 0x1484:
    case 0x1485:
    case 0x1486:
    case 0x1487:
    case 0x1490: {
        int lowest = -1;
        int best = -1;
        for (i = 0; i < count; i++) {
            if (!Ov020_AiIsListCardSelected(i)) {
                int id = gOv020_CardListCards[i].id;
                int value = Card_GetAttack(id) > Card_GetDefence(id) ? Card_GetAttack(id) : Card_GetDefence(id);
                if (lowest < 0 || value < lowest) {
                    lowest = value;
                    best = i;
                }
            }
        }
        return best;
    }
    case 0x12f9:
        for (i = 0; i < count; i++) {
            if (!Ov020_AiIsListCardSelected(i) && gOv020_CardListCards[i].player != 1 - player) {
                break;
            }
        }
        count = i;
        if (count == 0) {
            return -1;
        }
        break;
    case 0x133b:
        if (Ov020_CountActiveCards(0x135d) == 0) {
            for (i = 0; i < count; i++) {
                if (!Ov020_AiIsListCardSelected(i) && gOv020_CardListCards[i].id == card) {
                    return i;
                }
            }
        }
        break;
    case 0x133c:
        index = Ov020_AiFindUnselectedCardById(0x12ac);
        if (index >= 0) {
            return index;
        }
        break;
    case 0x10e4:
        index = Ov020_AiFindUnselectedCardById(0xfe5);
        if (index >= 0) {
            return index;
        }
        index = Ov020_AiFindUnselectedCardById(0x1477);
        if (index >= 0) {
            return index;
        }
        break;
    case 0x132f:
    case 0x13ed:
        do {
            index = Ov020_Random(count);
        } while (Ov020_AiIsListCardSelected(index));
        return index;
    case 0x170c: {
        int found = 0;
        u32 handCount = gOv020_HandCounts[player & 1].unk0;
        for (i = 0; i < handCount; i++) {
            if (Card_GetIcon(gOv020_Duel[player & 1].hand[i].id) == 6) {
                found = 1;
                break;
            }
            handCount = gOv020_Duel[player & 1].handCount;
        }
        if (!found) {
            for (i = 0; i < count; i++) {
                if (Card_GetIcon(gOv020_CardListCards[i].id) == 6) {
                    return i;
                }
            }
        }
        break;
    }
    case 0x1611:
        for (i = 0; i < count; i++) {
            if ((gOv020_CardList.areaAndOrder[i] & 0x1f) == 0xd) {
                return i;
            }
        }
        for (i = 0; i < count; i++) {
            if ((gOv020_CardList.areaAndOrder[i] & 0x1f) == 0xe) {
                return i;
            }
        }
        for (i = 0; i < count; i++) {
            if ((gOv020_CardList.areaAndOrder[i] & 0x1f) == 0xb) {
                return i;
            }
        }
        break;
    case 0x1590:
        index = Ov020_AiFindUnselectedCardByOwnerAndId(player, 0x1468);
        if (index >= 0) {
            return index;
        }
        index = Ov020_AiFindUnselectedCardByOwnerAndId(player, 0x14f0);
        if (index >= 0) {
            return index;
        }
        break;
    case 0x159c:
        index = Ov020_AiFindUnselectedCardByOwnerAndId(player, 0x1386);
        if (index >= 0) {
            return index;
        }
        index = Ov020_AiFindUnselectedCardByOwnerAndId(player, 0x1387);
        if (index >= 0) {
            return index;
        }
        index = Ov020_AiFindUnselectedCardByOwnerAndId(player, 0x1388);
        if (index >= 0) {
            return index;
        }
        index = Ov020_AiFindUnselectedCardByOwnerAndId(player, 0x16cb);
        if (index >= 0) {
            return index;
        }
        index = Ov020_AiFindUnselectedCardByOwnerAndId(player, 0x16e4);
        if (index >= 0) {
            return index;
        }
        break;
    case 0x1562:
        if (func_ov020_02244818(player, 0x12be)) {
            if (!Ov020_AiHasCardInHandOrField(player, 0x12be)) {
                index = Ov020_AiFindUnselectedCardByOwnerAndId(player, 0x12be);
                if (index >= 0) {
                    return index;
                }
            }
        } else {
            index = Ov020_AiFindUnselectedCardByOwnerAndId(player, 0x1562);
            if (index >= 0) {
                return index;
            }
        }
        break;
    case 0x1474:
        index = Ov020_AiFindUnselectedCardById(0xfb7);
        if (index >= 0) {
            return index;
        }
        index = Ov020_AiFindUnselectedCardById(0xfb8);
        if (index >= 0) {
            return index;
        }
        index = Ov020_AiFindUnselectedCardById(0xfb9);
        if (index >= 0) {
            return index;
        }
        index = Ov020_AiFindUnselectedCardById(0xfba);
        if (index >= 0) {
            return index;
        }
        if (func_ov020_02244818(player, 0x1645)) {
            index = Ov020_AiFindUnselectedCardById(0xfbb);
            if (index >= 0) {
                return index;
            }
        }
        break;
    }

    if (count > 0) {
        int maxAttack;
        int maxDefence = 0;
        int bestValue = 0;
        int best = -1;
        int available = 0;
        int attackOnly = 0;
        if (card == 0x1366 || card == 0x137d || card == 0x15e6) {
            attackOnly = 1;
        }
        if (!attackOnly) {
            int stats[7];
            maxAttack = 0;
            for (i = 0; i < 5; i++) {
                Ov020_ComputeCardStats(1 - player, i, (Ov020CardStats *)stats);
                if (maxAttack < stats[4]) {
                    maxAttack = stats[4];
                }
                if (maxDefence < stats[5]) {
                    maxDefence = stats[5];
                }
            }
            for (i = 0; i < count; i++) {
                if (!Ov020_AiIsListCardSelected(i) && !func_ov020_022463dc(card, i)) {
                    int id = gOv020_CardListCards[i].id;
                    int value = Card_GetAttack(id) > Card_GetDefence(id) ? Card_GetAttack(id) : Card_GetDefence(id);
                    if (bestValue < value && (maxAttack <= Card_GetAttack(id) ||
                        maxDefence < Card_GetAttack(id) || maxAttack <= Card_GetDefence(id))) {
                        bestValue = value;
                        best = i;
                    }
                }
            }
            if (best > -1) {
                return best;
            }
        }
        bestValue = 0;
        best = -1;
        for (i = 0; i < count; i++) {
            if (!Ov020_AiIsListCardSelected(i) && !func_ov020_022463dc(card, i)) {
                int id = gOv020_CardListCards[i].id;
                if (bestValue < Card_GetAttack(id)) {
                    bestValue = Card_GetAttack(id);
                    best = i;
                }
                available++;
            }
        }
        if (best > -1) {
            return best;
        }
        index = Ov020_Random(available);
        for (i = 0; i < count; i++) {
            if (!Ov020_AiIsListCardSelected(i) && index-- == 0) {
                break;
            }
        }
        return i;
    }
    return -1;
}
