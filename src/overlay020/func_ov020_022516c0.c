typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Ov020Effect Ov020Effect;

typedef struct {
    unsigned int card;
    int (*function)(Ov020Effect *effect, Ov020Effect *previous);
} CardFunctionEntry;

typedef struct {
    int unk0;
    int unk4;
} Ov020AiState;

typedef struct {
    u8 pad0[0x9b0];
    int unk9B0;
    u8 pad9B4[0x68];
    int unkA1C;
    u8 padA20[8];
    int unkA28;
} Unk_0228204c;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    int unk0;
    u8 pad4[8];
    u32 unkC;
    u8 pad10[0x148];
    Ov020CardWord unk158[1];
    u8 pad15C[0x670];
} UnkPlayer;

extern Ov020AiState data_ov020_0227f858;
extern Unk_0228204c data_ov020_0228204c;
extern const CardFunctionEntry gOv020_AiClosingPlayCards[46];
extern UnkCount data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];

extern int func_ov020_02251a84(int player, const CardFunctionEntry *rule);
extern int func_ov020_02250d90(int player);
extern int Ov020_CountSpellsAndTrapsWithFilters(int player, int countFaceUp, int countFaceDown, int includeFieldZone);
extern int Ov020_CountMonstersInGrave(int player);
extern int func_ov020_0223c49c(int player, int copy);
extern void func_ov020_0222c098(int player, int slot, int index, int action);

int func_ov020_022516c0(void) {
    int player = data_ov020_0228204c.unk9B0;
    u32 i;
    const CardFunctionEntry *rule;
    int id;
    Ov020CardWord *entry;
    int useCard;

    switch (data_ov020_0227f858.unk4) {
    case 0:
        for (i = 0, rule = gOv020_AiClosingPlayCards; i < 46; i++, rule++) {
            if (func_ov020_02251a84(player, rule) != 0) {
                return 0;
            }
        }
        data_ov020_0227f858.unk4++;
    case 1:
        if (func_ov020_02250d90(player) != 0) {
            return 0;
        }
        data_ov020_0227f858.unk4++;
    case 2:
        i = 0;
        if (i < data_ov020_02281058[player & 1].unk0) {
            do {
                entry = &data_ov020_0228104c[player & 1].unk158[i];
                id = entry->id;
                useCard = 0;
                switch (id) {
                case 0xfde:
                case 0xfdf:
                case 0xfe9:
                case 0x111c:
                case 0x1299:
                case 0x138a:
                case 0x13e9:
                case 0x1466:
                case 0x1483:
                case 0x1484:
                case 0x1485:
                case 0x1486:
                case 0x1487:
                case 0x14fc:
                case 0x16c5:
                case 0x16c6:
                case 0x16c7:
                case 0x16c8:
                case 0x16c9:
                case 0x16cb:
                case 0x16e4:
                    useCard = 1;
                    break;
                case 0x1578:
                    useCard = Ov020_CountSpellsAndTrapsWithFilters(player, 0, 1, 0) > 0;
                    break;
                case 0x1488:
                    useCard = Ov020_CountMonstersInGrave(1 - player) == 0;
                    break;
                }
                if (useCard && func_ov020_0223c49c(player, entry->player + (entry->index << 1))) {
                    data_ov020_0228204c.unkA28 = player;
                    func_ov020_0222c098(player, 0xb, i, 2);
                    data_ov020_0228204c.unkA1C = 1;
                    return 0;
                }
                i++;
            } while (i < data_ov020_0228104c[player & 1].unkC);
        }
        data_ov020_0227f858.unk4++;
    }
    return 1;
}
