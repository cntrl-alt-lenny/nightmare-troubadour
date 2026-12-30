typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0;
    int unk4;
    u32 unk8;
    u16 unkC[95];
    u16 unkCA[15];
} Ov020DuelDeck;

typedef struct {
    u32 unk0;
    u8 pad4[0xe4];
} Ov020DeckField;

typedef struct {
    int randomSeed;
    int localPlayer;
    int playerType[2];
    int startingPlayer;
    Ov020DuelDeck unk14[2];
    int unk1E4;
    int unk1E8;
} Ov020DuelInfo;

typedef struct {
    u8 pad0[0x9b0];
    int turnPlayer;
    u32 unk9B4;
    u8 pad9B8[0x10];
    int unk9C8;
} Unk_0228204c;

typedef struct SharedState {
    u8 pad0[0xb6c];
    u32 unkb6c;
    int unkb70;
    u8 padb74[0x10];
    int unkb84;
} SharedState;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} UnkPlayerField;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} UnkPlayer;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} Unk_Player;

extern Ov020DuelInfo gOv020_DuelInfo;
extern Unk_0228204c data_ov020_0228204c;
extern SharedState gSharedState;
extern UnkPlayer data_ov020_0228104c[];
extern Unk_Player data_ov020_0228105c[];
extern UnkPlayerField data_ov020_0228106c[];
extern UnkPlayerField data_ov020_02281070[];
extern UnkPlayerField data_ov020_02281074[];
extern UnkPlayerField data_ov020_02281078[];
extern UnkPlayerField data_ov020_0228107c[];
extern UnkPlayerField data_ov020_02281080[];
/* The decks inside gOv020_DuelInfo, and their third word, are also reached through own symbols. */
extern Ov020DuelDeck data_ov020_0227fa48[];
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
        return gOv020_DuelInfo.unk1E4 == 1 ? 0 : data_ov020_0228204c.unk9B4 + 1;
    case 4: {
        int result = 0;
        int linked = 0;
        int inScene = 0;

        if (gSharedState.unkb6c >= 10 && gSharedState.unkb6c <= 13) {
            inScene = 1;
        }
        if (inScene && data_ov020_0228204c.unk9C8 == 0) {
            linked = 1;
        }
        if (linked && gOv020_DuelInfo.unk1E4 != 2) {
            result = 1;
        }
        return result;
    }
    case 5:
        return data_ov020_0228204c.unk9C8;
    case 3:
        if (gSharedState.unkb70 == 1 && gSharedState.unkb84 == 1) {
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
        return data_ov020_0228204c.unk9B4 + 1 <= 5;
    case 0x13: {
        int result = 0;

        if (data_ov020_0228104c[gOv020_DuelInfo.localPlayer & 1].unk0 <= 1000
                && data_ov020_0228104c[gOv020_DuelInfo.localPlayer & 1].unk0 > 100) {
            result = 1;
        }
        return result;
    }
    case 0x14:
        return data_ov020_0228104c[gOv020_DuelInfo.localPlayer & 1].unk0 <= 100;
    case 0x15:
        if (gOv020_DuelInfo.unk1E8 == 1) {
            return 0;
        }
        return Ov020_GetDuelRecord(0x19) == 0;
    case 0x16:
        return Ov020_GetDuelRecord(7) >= 20000;
    case 0x18: {
        int result = 0;

        if (data_ov020_0228105c[gOv020_DuelInfo.localPlayer & 1].unk0 <= 5
                && data_ov020_0228105c[gOv020_DuelInfo.localPlayer & 1].unk0 != 0) {
            result = 1;
        }
        return result;
    }
    case 0x19:
        return data_ov020_0228105c[gOv020_DuelInfo.localPlayer & 1].unk0 == 0;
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
        if (gOv020_DuelInfo.unk1E8 == 1) {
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
        if (gOv020_DuelInfo.unk1E8 == 1) {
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
        size = data_ov020_0227fa48[gOv020_DuelInfo.localPlayer].unk0;
        for (i = 0; i < size; i++, size = gOv020_DuelInfo.unk14[gOv020_DuelInfo.localPlayer].unk0) {
            if (Card_IsMonster(gOv020_DuelInfo.unk14[gOv020_DuelInfo.localPlayer].unkC[i])) {
                return 0;
            }
        }
        return 1;
    }
    case 0x4f: {
        int i;

        size = data_ov020_0227fa48[gOv020_DuelInfo.localPlayer].unk0;
        for (i = 0; i < size; i++, size = gOv020_DuelInfo.unk14[gOv020_DuelInfo.localPlayer].unk0) {
            if (func_02027604(gOv020_DuelInfo.unk14[gOv020_DuelInfo.localPlayer].unkC[i]) == 0) {
                return 0;
            }
        }
        size = data_ov020_0227fa48[gOv020_DuelInfo.localPlayer ^ 1].unk0;
        for (i = 0; i < size; i++, size = gOv020_DuelInfo.unk14[gOv020_DuelInfo.localPlayer ^ 1].unk0) {
            if (func_02027604(gOv020_DuelInfo.unk14[gOv020_DuelInfo.localPlayer ^ 1].unkC[i]) == 0) {
                return 1;
            }
        }
        return 0;
    }
    case 0x50: {
        int i;

        size = data_ov020_0227fa48[gOv020_DuelInfo.localPlayer].unk0;
        for (i = 0; i < size; i++, size = gOv020_DuelInfo.unk14[gOv020_DuelInfo.localPlayer].unk0) {
            if (func_02027604(gOv020_DuelInfo.unk14[gOv020_DuelInfo.localPlayer].unkC[i]) != 3) {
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
            id = gOv020_DuelInfo.unk14[gOv020_DuelInfo.localPlayer].unkCA[i];
            for (j = i + 1; j < size; j++, size = gOv020_DuelInfo.unk14[gOv020_DuelInfo.localPlayer].unk8) {
                if (Card_HasSameName(id, gOv020_DuelInfo.unk14[gOv020_DuelInfo.localPlayer].unkCA[j])) {
                    return 0;
                }
            }
        }
        size = data_ov020_0227fa48[gOv020_DuelInfo.localPlayer].unk0;
        for (i = 0; i < size; i++) {
            id = gOv020_DuelInfo.unk14[gOv020_DuelInfo.localPlayer].unkC[i];
            for (j = i + 1; j < size; j++, size = gOv020_DuelInfo.unk14[gOv020_DuelInfo.localPlayer].unk0) {
                if (Card_HasSameName(id, gOv020_DuelInfo.unk14[gOv020_DuelInfo.localPlayer].unkC[j])) {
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
        for (i = 0; i < size; i++, size = gOv020_DuelInfo.unk14[gOv020_DuelInfo.localPlayer].unk8) {
            id = gOv020_DuelInfo.unk14[gOv020_DuelInfo.localPlayer].unkCA[i];
            if (Card_IsMonster(id)) {
                if (type == 0) {
                    type = Card_GetType(id);
                } else if (type != Card_GetType(id)) {
                    return 0;
                }
                count++;
            }
        }
        size = data_ov020_0227fa48[gOv020_DuelInfo.localPlayer].unk0;
        for (i = 0; i < size; i++, size = gOv020_DuelInfo.unk14[gOv020_DuelInfo.localPlayer].unk0) {
            id = gOv020_DuelInfo.unk14[gOv020_DuelInfo.localPlayer].unkC[i];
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
        for (i = 0; i < size; i++, size = gOv020_DuelInfo.unk14[gOv020_DuelInfo.localPlayer].unk8) {
            id = gOv020_DuelInfo.unk14[gOv020_DuelInfo.localPlayer].unkCA[i];
            if (Card_IsMonster(id)) {
                if (attribute == 0) {
                    attribute = Card_GetAttribute(id);
                } else if (attribute != Card_GetAttribute(id)) {
                    return 0;
                }
                count++;
            }
        }
        size = data_ov020_0227fa48[gOv020_DuelInfo.localPlayer].unk0;
        for (i = 0; i < size; i++, size = gOv020_DuelInfo.unk14[gOv020_DuelInfo.localPlayer].unk0) {
            id = gOv020_DuelInfo.unk14[gOv020_DuelInfo.localPlayer].unkC[i];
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
        for (i = 0; i < size; i++, size = gOv020_DuelInfo.unk14[gOv020_DuelInfo.localPlayer].unk8) {
            levels |= 1 << Card_GetLevel(gOv020_DuelInfo.unk14[gOv020_DuelInfo.localPlayer].unkCA[i]);
        }
        size = data_ov020_0227fa48[gOv020_DuelInfo.localPlayer].unk0;
        for (i = 0; i < size; i++, size = gOv020_DuelInfo.unk14[gOv020_DuelInfo.localPlayer].unk0) {
            levels |= 1 << Card_GetLevel(gOv020_DuelInfo.unk14[gOv020_DuelInfo.localPlayer].unkC[i]);
        }
        return levels >> 1 == 0xfff;
    }
    case 0x55: {
        int count = 0;
        int i;
        int level;

        size = data_ov020_0227fa50[gOv020_DuelInfo.localPlayer].unk0;
        for (i = 0; i < size; i++, size = gOv020_DuelInfo.unk14[gOv020_DuelInfo.localPlayer].unk8) {
            level = Card_GetLevel(gOv020_DuelInfo.unk14[gOv020_DuelInfo.localPlayer].unkCA[i]);
            if (level > 1) {
                return 0;
            }
            if (level == 1) {
                count++;
            }
        }
        size = data_ov020_0227fa48[gOv020_DuelInfo.localPlayer].unk0;
        for (i = 0; i < size; i++, size = gOv020_DuelInfo.unk14[gOv020_DuelInfo.localPlayer].unk0) {
            level = Card_GetLevel(gOv020_DuelInfo.unk14[gOv020_DuelInfo.localPlayer].unkC[i]);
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
        for (i = 0; i < size; i++, size = gOv020_DuelInfo.unk14[gOv020_DuelInfo.localPlayer].unk8) {
            if (Card_IsEffectMonster(gOv020_DuelInfo.unk14[gOv020_DuelInfo.localPlayer].unkCA[i])) {
                return 0;
            }
        }
        size = data_ov020_0227fa48[gOv020_DuelInfo.localPlayer].unk0;
        for (i = 0; i < size; i++, size = gOv020_DuelInfo.unk14[gOv020_DuelInfo.localPlayer].unk0) {
            if (Card_IsEffectMonster(gOv020_DuelInfo.unk14[gOv020_DuelInfo.localPlayer].unkC[i])) {
                return 0;
            }
        }
        return 1;
    }
    case 0x57:
        return data_02094d00[gOv020_DuelInfo.localPlayer] >= func_02012f04() + 1;
    case 0x17:
        return data_ov020_0228104c[gOv020_DuelInfo.localPlayer & 1].unk0 == 0x1662;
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
