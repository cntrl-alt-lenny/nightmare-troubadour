typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Ov020Effect {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 unk2_14 : 2;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 unk6[7];
    u32 unk14;
} Ov020Effect;

typedef struct {
    unsigned int card;
    int (*function)(Ov020Effect *effect, Ov020Effect *previous);
} CardFunctionEntry;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
    u32 unk4;
    u32 unk8;
    int unkC;
    u32 unk10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0xc];
    u32 unkC;
    u8 pad10[0x7cc - 0x10];
} UnkPlayer;

typedef struct {
    u8 pad0[0xa1c];
    int unkA1C;
    u8 padA20[0xa28 - 0xa20];
    int unkA28;
} Unk_0228204c;

extern const CardFunctionEntry gOv020_AiMainPhaseOneCards[0x61];
extern UnkPlayer data_ov020_0228104c[];
extern Unk_0228204c data_ov020_0228204c;

extern int func_ov020_02251a84(int player, const CardFunctionEntry *rule);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern int func_ov020_021b9da4(int index);
extern void func_ov020_0222bd4c(int player, int card);
extern int func_ov020_021b9e2c(void);
extern int Ov020_CountSpellsAndTrapsWithFilters(int player, int countFaceUp, int countFaceDown, int includeFieldZone);
extern int Ov020_CountMonsters(int player);
extern int Ov020_CountMonstersWithFilters(int player, int faceUpOnly, int attackOnly);
extern int Ov020_CountActiveCards(int id);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c27a8(int player, int slot);
extern int func_ov020_021c26cc(int player, int slot);
extern int Ov020_CountFittingSlotsOf(Ov020Effect *effect, int player);
extern int Ov020_AiCompareBoards(int player);
extern int Ov020_CountSpellsAndTraps(int player);
extern void func_ov020_0222c098(int player, int slot, int index, int action);

static inline int CountTargets(int player, int slot, int id, int opponent) {
    Ov020Effect effect = {0};

    effect.id = id;
    effect.player = player;
    effect.slot = slot;
    effect.copy = (u16)(func_ov020_021ca8b8(player, slot)->copyLow
            + func_ov020_021ca8b8(player, slot)->copyHigh * 2);
    effect.category = 1;
    return Ov020_CountFittingSlotsOf(&effect, opponent);
}

int func_ov020_02250d90(int player) {
    int slot;
    const CardFunctionEntry *rule;

    for (slot = 0, rule = gOv020_AiMainPhaseOneCards;
            slot < sizeof(gOv020_AiMainPhaseOneCards) / sizeof(gOv020_AiMainPhaseOneCards[0]);
            slot++, rule++) {
        if (func_ov020_02251a84(player, rule) != 0) {
            return 1;
        }
    }
    if (Ov020_CountListableCards(player, 0xfffe, 13) != 0) {
        while (func_ov020_021b9e2c() > 0) {
            func_ov020_0222bd4c(player, func_ov020_021b9da4(0));
            return 1;
        }
    }
    if (Ov020_CountListableCards(player, 0xfffe, 12) != 0) {
        for (slot = 0; slot < func_ov020_021b9e2c(); slot++) {
            int useCard;
            int card = func_ov020_021b9da4(slot);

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
                func_ov020_0222bd4c(player, card);
                return 1;
            }
        }
    }
    if (Ov020_CountActiveCards(0x166c) != 0) {
        return 0;
    }
    for (slot = 0; slot <= 4; slot++) {
        int id = func_ov020_021ca8b8(player, slot)->id;

        if (func_ov020_021c27a8(player, slot) == 0) {
            continue;
        }
        if (func_ov020_021c26cc(player, slot) != 0) {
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
                useEffect = data_ov020_0228104c[player & 1].unkC < 5;
                break;
            case 0x11f0:
            case 0x1489:
                useEffect = Ov020_CountSpellsAndTraps(1 - player) > 1;
                break;
            }
            if (useEffect) {
                data_ov020_0228204c.unkA28 = player;
                data_ov020_0228204c.unkA1C = 1;
                func_ov020_0222c098(player, slot, 0, 5);
                return 1;
            }
        } else if (func_ov020_021ca8b8(player, slot)->unk8 != 0) {
            int useEffect = 0;

            switch (id) {
            case 0x1005:
                useEffect = CountTargets(player, slot, id, 1 - player) > 0;
                break;
            }
            if (useEffect) {
                data_ov020_0228204c.unkA28 = player;
                data_ov020_0228204c.unkA1C = 1;
                func_ov020_0222c098(player, slot, 0, 8);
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
                data_ov020_0228204c.unkA28 = player;
                data_ov020_0228204c.unkA1C = 1;
                func_ov020_0222c098(player, slot, 0, 9);
                return 1;
            }
        }
    }
    return 0;
}
