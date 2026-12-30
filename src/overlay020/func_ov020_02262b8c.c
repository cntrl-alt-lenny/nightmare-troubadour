#include "game/ov020_duel.h"
#include "game/ov020_duel_info.h"
#include "game/ov020_player_fields.h"
#include "game/ov020_turn_view.h"
#include "game/shared_scene.h"

typedef struct {
    u32 unk0;
    u8 pad4[0xe4];
} Ov020DeckField;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} UnkPlayerField;

extern UnkPlayerField data_ov020_0228106c[];
extern UnkPlayerField data_ov020_02281070[];
extern UnkPlayerField data_ov020_02281074[];
extern UnkPlayerField data_ov020_02281078[];
extern UnkPlayerField data_ov020_0228107c[];
extern UnkPlayerField data_ov020_02281080[];
/* The decks inside gOv020_DuelInfo, and their third word, are also reached through own symbols. */
extern DeckCards data_ov020_0227fa48[];
extern Ov020DeckField data_ov020_0227fa50[];
extern int data_02094d00[2];

extern int Ov020_GetDuelRecord(int id);
extern int Card_IsMonster(int id);
extern int func_02027604(int id);
extern int Card_HasSameName(int first, int second);
extern u32 Card_GetType(int id);
extern u32 Card_GetAttribute(int id);
extern u32 Card_GetLevel(int id);
extern int Card_IsEffectMonster(int id);
extern int func_02012f04(void);

int func_ov020_02262b8c(int bonus) {
    u32 size;

    switch (bonus) {
    case 1:
        return gOv020_DuelInfo.winner == 1 ? 0 : data_ov020_0228204c.turnCount + 1;
    case 4: {
        int result = 0;
        int linked = 0;
        int inScene = 0;

        if (gSharedState.fieldBackground >= 10 && gSharedState.fieldBackground <= 13) {
            inScene = 1;
        }
        if (inScene && data_ov020_0228204c.linked == 0) {
            linked = 1;
        }
        if (linked && gOv020_DuelInfo.winner != 2) {
            result = 1;
        }
        return result;
    }
    case 5:
        return data_ov020_0228204c.linked;
    case 3:
        if (gSharedState.duelType == 1 && gSharedState.duelResult == 1) {
            return 1;
        }
        return 0;
    case 8:
        return Ov020_GetDuelRecord(0x21);
    case 9:
        return data_ov020_02281070[gOv020_DuelInfo.localPlayer & 1].unk0;
    case 0xa:
        return data_ov020_02281074[gOv020_DuelInfo.localPlayer & 1].unk0;
    case 0xb:
        return data_ov020_0228106c[(gOv020_DuelInfo.localPlayer ^ 1) & 1].unk0;
    case 0xc:
        return data_ov020_02281080[gOv020_DuelInfo.localPlayer & 1].unk0;
    case 0xd:
        return data_ov020_0228107c[gOv020_DuelInfo.localPlayer & 1].unk0;
    case 0xe:
        return data_ov020_02281078[gOv020_DuelInfo.localPlayer & 1].unk0;
    case 0xf:
        return Ov020_GetDuelRecord(0x22);
    case 0x10:
        return data_ov020_0228204c.turnCount + 1 <= 5;
    case 0x13: {
        int result = 0;

        if (gOv020_Duel.players[gOv020_DuelInfo.localPlayer & 1].lifePoints <= 1000
                && gOv020_Duel.players[gOv020_DuelInfo.localPlayer & 1].lifePoints > 100) {
            result = 1;
        }
        return result;
    }
    case 0x14:
        return gOv020_Duel.players[gOv020_DuelInfo.localPlayer & 1].lifePoints <= 100;
    case 0x15:
        if (gOv020_DuelInfo.result == 1) {
            return 0;
        }
        return Ov020_GetDuelRecord(0x19) == 0;
    case 0x16:
        return Ov020_GetDuelRecord(7) >= 20000;
    case 0x18: {
        int result = 0;

        if (gOv020_Duel_DeckCount[gOv020_DuelInfo.localPlayer & 1].value <= 5
                && gOv020_Duel_DeckCount[gOv020_DuelInfo.localPlayer & 1].value != 0) {
            result = 1;
        }
        return result;
    }
    case 0x19:
        return gOv020_Duel_DeckCount[gOv020_DuelInfo.localPlayer & 1].value == 0;
    case 0x1a:
        if (Ov020_GetDuelRecord(0xb) >= 50) {
            return 50;
        }
        return Ov020_GetDuelRecord(0xb);
    case 0x1b:
        if (Ov020_GetDuelRecord(0xc) >= 50) {
            return 50;
        }
        return Ov020_GetDuelRecord(0xc);
    case 0x1c:
        return Ov020_GetDuelRecord(0x1c) == 0;
    case 0x1d:
        return Ov020_GetDuelRecord(0x1d) == 0;
    case 0x1e:
        return Ov020_GetDuelRecord(0xd);
    case 0x1f:
        return Ov020_GetDuelRecord(0xe);
    case 0x20:
        return Ov020_GetDuelRecord(9);
    case 0x21:
        return Ov020_GetDuelRecord(0xa) == 0;
    case 0x33:
        return Ov020_GetDuelRecord(0x1e);
    case 0x23:
        return Ov020_GetDuelRecord(0);
    case 0x24:
        return Ov020_GetDuelRecord(1);
    case 0x25:
        return Ov020_GetDuelRecord(8);
    case 0x26:
        return Ov020_GetDuelRecord(4);
    case 0x2a:
        return Ov020_GetDuelRecord(6);
    case 0x2b:
        return Ov020_GetDuelRecord(5);
    case 0x22:
        return Ov020_GetDuelRecord(0xf);
    case 0x2c:
        return Ov020_GetDuelRecord(0x10);
    case 0x2d:
        return Ov020_GetDuelRecord(0x11);
    case 0x2e:
        return Ov020_GetDuelRecord(0x12);
    case 0x2f:
        return Ov020_GetDuelRecord(0x13);
    case 0x30:
        return Ov020_GetDuelRecord(0x17);
    case 0x31:
        if (Ov020_GetDuelRecord(0x14) >= 50) {
            return 50;
        }
        return Ov020_GetDuelRecord(0x14);
    case 0x32:
        return Ov020_GetDuelRecord(0x15);
    case 0x12:
        if (gOv020_DuelInfo.result == 1) {
            return 0;
        }
        return data_ov020_0228204c.turnPlayer != gOv020_DuelInfo.localPlayer;
    case 0x27:
        return Ov020_GetDuelRecord(0x1a);
    case 0x28:
        if (Ov020_GetDuelRecord(3) > 0 && Ov020_GetDuelRecord(2) == 0) {
            return 1;
        }
        return 0;
    case 0x29:
        if (Ov020_GetDuelRecord(2) > 0 && Ov020_GetDuelRecord(3) == 0) {
            return 1;
        }
        return 0;
    case 0x11:
        if (gOv020_DuelInfo.result == 1) {
            return 0;
        }
        return Ov020_GetDuelRecord(0x1b);
    case 0x34:
        return Ov020_GetDuelRecord(0x1f);
    case 0x35:
        return Ov020_GetDuelRecord(0x20);
    case 0x36:
    case 0x37:
    case 0x38:
    case 0x39:
    case 0x3a:
    case 0x3b:
    case 0x3c:
    case 0x3d:
    case 0x3e:
    case 0x3f:
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
        return Ov020_GetDuelRecord(bonus - 0x13);
    case 0x4e: {
        int i;

        if (data_ov020_0227fa50[gOv020_DuelInfo.localPlayer].unk0 != 0) {
            return 0;
        }
        size = data_ov020_0227fa48[gOv020_DuelInfo.localPlayer].count;
        for (i = 0; i < size; i++, size = gOv020_DuelInfo.startingDecks[gOv020_DuelInfo.localPlayer].count) {
            if (Card_IsMonster(gOv020_DuelInfo.startingDecks[gOv020_DuelInfo.localPlayer].cards[i])) {
                return 0;
            }
        }
        return 1;
    }
    case 0x4f: {
        int i;

        size = data_ov020_0227fa48[gOv020_DuelInfo.localPlayer].count;
        for (i = 0; i < size; i++, size = gOv020_DuelInfo.startingDecks[gOv020_DuelInfo.localPlayer].count) {
            if (func_02027604(gOv020_DuelInfo.startingDecks[gOv020_DuelInfo.localPlayer].cards[i]) == 0) {
                return 0;
            }
        }
        size = data_ov020_0227fa48[gOv020_DuelInfo.localPlayer ^ 1].count;
        for (i = 0; i < size; i++, size = gOv020_DuelInfo.startingDecks[gOv020_DuelInfo.localPlayer ^ 1].count) {
            if (func_02027604(gOv020_DuelInfo.startingDecks[gOv020_DuelInfo.localPlayer ^ 1].cards[i]) == 0) {
                return 1;
            }
        }
        return 0;
    }
    case 0x50: {
        int i;

        size = data_ov020_0227fa48[gOv020_DuelInfo.localPlayer].count;
        for (i = 0; i < size; i++, size = gOv020_DuelInfo.startingDecks[gOv020_DuelInfo.localPlayer].count) {
            if (func_02027604(gOv020_DuelInfo.startingDecks[gOv020_DuelInfo.localPlayer].cards[i]) != 3) {
                return 0;
            }
        }
        return 1;
    }
    case 0x51: {
        int i;
        int id;
        int j;

        size = data_ov020_0227fa50[gOv020_DuelInfo.localPlayer].unk0;
        for (i = 0; i < size; i++) {
            id = gOv020_DuelInfo.startingDecks[gOv020_DuelInfo.localPlayer].fusion[i];
            for (j = i + 1; j < size; j++, size = gOv020_DuelInfo.startingDecks[gOv020_DuelInfo.localPlayer].fusionCount) {
                if (Card_HasSameName(id, gOv020_DuelInfo.startingDecks[gOv020_DuelInfo.localPlayer].fusion[j])) {
                    return 0;
                }
            }
        }
        size = data_ov020_0227fa48[gOv020_DuelInfo.localPlayer].count;
        for (i = 0; i < size; i++) {
            id = gOv020_DuelInfo.startingDecks[gOv020_DuelInfo.localPlayer].cards[i];
            for (j = i + 1; j < size; j++, size = gOv020_DuelInfo.startingDecks[gOv020_DuelInfo.localPlayer].count) {
                if (Card_HasSameName(id, gOv020_DuelInfo.startingDecks[gOv020_DuelInfo.localPlayer].cards[j])) {
                    return 0;
                }
            }
        }
        return 1;
    }
    case 0x52: {
        u32 type = 0;
        int count = 0;
        int i;
        int id;

        size = data_ov020_0227fa50[gOv020_DuelInfo.localPlayer].unk0;
        for (i = 0; i < size; i++, size = gOv020_DuelInfo.startingDecks[gOv020_DuelInfo.localPlayer].fusionCount) {
            id = gOv020_DuelInfo.startingDecks[gOv020_DuelInfo.localPlayer].fusion[i];
            if (Card_IsMonster(id)) {
                if (type == 0) {
                    type = Card_GetType(id);
                } else if (type != Card_GetType(id)) {
                    return 0;
                }
                count++;
            }
        }
        size = data_ov020_0227fa48[gOv020_DuelInfo.localPlayer].count;
        for (i = 0; i < size; i++, size = gOv020_DuelInfo.startingDecks[gOv020_DuelInfo.localPlayer].count) {
            id = gOv020_DuelInfo.startingDecks[gOv020_DuelInfo.localPlayer].cards[i];
            if (Card_IsMonster(id)) {
                if (type == 0) {
                    type = Card_GetType(id);
                } else if (type != Card_GetType(id)) {
                    return 0;
                }
                count++;
            }
        }
        return count >= 8;
    }
    case 0x53: {
        u32 attribute = 0;
        int count = 0;
        int i;
        int id;

        size = data_ov020_0227fa50[gOv020_DuelInfo.localPlayer].unk0;
        for (i = 0; i < size; i++, size = gOv020_DuelInfo.startingDecks[gOv020_DuelInfo.localPlayer].fusionCount) {
            id = gOv020_DuelInfo.startingDecks[gOv020_DuelInfo.localPlayer].fusion[i];
            if (Card_IsMonster(id)) {
                if (attribute == 0) {
                    attribute = Card_GetAttribute(id);
                } else if (attribute != Card_GetAttribute(id)) {
                    return 0;
                }
                count++;
            }
        }
        size = data_ov020_0227fa48[gOv020_DuelInfo.localPlayer].count;
        for (i = 0; i < size; i++, size = gOv020_DuelInfo.startingDecks[gOv020_DuelInfo.localPlayer].count) {
            id = gOv020_DuelInfo.startingDecks[gOv020_DuelInfo.localPlayer].cards[i];
            if (Card_IsMonster(id)) {
                if (attribute == 0) {
                    attribute = Card_GetAttribute(id);
                } else if (attribute != Card_GetAttribute(id)) {
                    return 0;
                }
                count++;
            }
        }
        return count >= 8;
    }
    case 0x54: {
        int levels = 0;
        int i;

        size = data_ov020_0227fa50[gOv020_DuelInfo.localPlayer].unk0;
        for (i = 0; i < size; i++, size = gOv020_DuelInfo.startingDecks[gOv020_DuelInfo.localPlayer].fusionCount) {
            levels |= 1 << Card_GetLevel(gOv020_DuelInfo.startingDecks[gOv020_DuelInfo.localPlayer].fusion[i]);
        }
        size = data_ov020_0227fa48[gOv020_DuelInfo.localPlayer].count;
        for (i = 0; i < size; i++, size = gOv020_DuelInfo.startingDecks[gOv020_DuelInfo.localPlayer].count) {
            levels |= 1 << Card_GetLevel(gOv020_DuelInfo.startingDecks[gOv020_DuelInfo.localPlayer].cards[i]);
        }
        return levels >> 1 == 0xfff;
    }
    case 0x55: {
        int count = 0;
        int i;
        int level;

        size = data_ov020_0227fa50[gOv020_DuelInfo.localPlayer].unk0;
        for (i = 0; i < size; i++, size = gOv020_DuelInfo.startingDecks[gOv020_DuelInfo.localPlayer].fusionCount) {
            level = Card_GetLevel(gOv020_DuelInfo.startingDecks[gOv020_DuelInfo.localPlayer].fusion[i]);
            if (level > 1) {
                return 0;
            }
            if (level == 1) {
                count++;
            }
        }
        size = data_ov020_0227fa48[gOv020_DuelInfo.localPlayer].count;
        for (i = 0; i < size; i++, size = gOv020_DuelInfo.startingDecks[gOv020_DuelInfo.localPlayer].count) {
            level = Card_GetLevel(gOv020_DuelInfo.startingDecks[gOv020_DuelInfo.localPlayer].cards[i]);
            if (level > 1) {
                return 0;
            }
            if (level == 1) {
                count++;
            }
        }
        return count >= 8;
    }
    case 0x56: {
        int i;

        size = data_ov020_0227fa50[gOv020_DuelInfo.localPlayer].unk0;
        for (i = 0; i < size; i++, size = gOv020_DuelInfo.startingDecks[gOv020_DuelInfo.localPlayer].fusionCount) {
            if (Card_IsEffectMonster(gOv020_DuelInfo.startingDecks[gOv020_DuelInfo.localPlayer].fusion[i])) {
                return 0;
            }
        }
        size = data_ov020_0227fa48[gOv020_DuelInfo.localPlayer].count;
        for (i = 0; i < size; i++, size = gOv020_DuelInfo.startingDecks[gOv020_DuelInfo.localPlayer].count) {
            if (Card_IsEffectMonster(gOv020_DuelInfo.startingDecks[gOv020_DuelInfo.localPlayer].cards[i])) {
                return 0;
            }
        }
        return 1;
    }
    case 0x57:
        return data_02094d00[gOv020_DuelInfo.localPlayer] >= func_02012f04() + 1;
    case 0x17:
        return gOv020_Duel.players[gOv020_DuelInfo.localPlayer & 1].lifePoints == 0x1662;
    case 0x45:
        return Ov020_GetDuelRecord(0x32);
    case 0x46:
        return Ov020_GetDuelRecord(0x33);
    case 0x47:
        return Ov020_GetDuelRecord(0x34);
    case 0x48:
        return Ov020_GetDuelRecord(0x35);
    case 0x49:
        return Ov020_GetDuelRecord(0x36);
    case 0x4a:
        return Ov020_GetDuelRecord(0x37);
    case 0x4b:
        return Ov020_GetDuelRecord(0x38);
    case 0x4c:
        return Ov020_GetDuelRecord(0x39);
    case 0x4d:
        return Ov020_GetDuelRecord(0x3a);
    }
    return 0;
}
