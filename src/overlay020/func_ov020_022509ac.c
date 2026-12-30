typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 2;
    u16 swapPlayer : 1;
    u16 unk2_15 : 1;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 unk6;
    u32 unk8[4];
} Ov020Effect;

typedef struct {
    u32 card;
    int (*function)(Ov020Effect *effect, Ov020Effect *previous);
} CardFunctionEntry;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u8 pad0[0xc];
    u32 handCount;
    u8 pad10[0x148];
    Ov020CardWord hand[(0x7cc - 0x158) / 4];
} UnkPlayer;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
} Ov020AiState;

typedef struct {
    u8 pad0[0x9b0];
    int unk9B0;
    u8 pad9B4[0x68];
    int unkA1C;
    u8 padA20[8];
    int unkA28;
} Unk_0228204c;

extern Ov020AiState data_ov020_0227f858;
extern Unk_0228204c data_ov020_0228204c;
extern const CardFunctionEntry gOv020_AiOpeningPlayRules[43];
extern UnkCount data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];

extern int func_ov020_02251a84(int player, const CardFunctionEntry *rule);
extern int Ov020_FindFreeSpellZone(int player);
extern int func_ov020_02244768(int player);
extern int func_ov020_021ca130(int player, int cardId);
extern int func_ov020_02244cfc(int player, u16 id);
extern int func_ov020_021ca0fc(int player);
extern int Ov020_IsSpellTrapSetBlocked(int cardId);
extern u32 Card_GetType(int id);
extern u32 Card_GetIcon(int id);
extern int Ov020_CountActiveCards(int id);
extern void func_ov020_0222c098(int player, int slot, int index, int action);
extern int func_ov020_02246718(int player, int copy, int mode);
extern int func_ov020_0223c49c(int player, int copy);
extern void func_ov020_02220e5c(int event, u32 details);

int func_ov020_022509ac(void) {
    int player = data_ov020_0228204c.unk9B0;
    int accept;
    int id;
    int result;
    u32 i;

    switch (data_ov020_0227f858.unk4) {
    case 0:
        for (i = 0; i < 43; i++) {
            if (func_ov020_02251a84(player, &gOv020_AiOpeningPlayRules[i]) != 0) {
                return 0;
            }
        }
        data_ov020_0227f858.unk4++;
        /* fall through */
    case 1:
        if (Ov020_FindFreeSpellZone(player) >= 0 && func_ov020_02244768(player) != 0) {
            if (data_ov020_0227f858.unk8 < data_ov020_02281058[player & 1].unk0) {
                do {
                    id = data_ov020_0228104c[player & 1].hand[data_ov020_0227f858.unk8].id;
                    if (func_ov020_021ca130(player, id) != 0 && func_ov020_02244cfc(player, id) != 0 &&
                        func_ov020_021ca0fc(player) != 0 && Ov020_IsSpellTrapSetBlocked(id) == 0) {
                        accept = 0;
                        switch (Card_GetType(id)) {
                        case 0x16:
                            if (Card_GetIcon(id) == 5 || Ov020_CountActiveCards(0x49c) != 0) {
                                accept = 1;
                            }
                            break;
                        case 0x17:
                            accept = 1;
                            break;
                        }
                        if (player != data_ov020_0228104c[player & 1].hand[data_ov020_0227f858.unk8].copyLow) {
                            accept = 0;
                        }
                        switch (id) {
                        case 0x10dd:
                            accept = 1;
                            break;
                        case 0x131e:
                            accept = 1;
                            break;
                        case 0x138f:
                            accept = 0;
                            break;
                        }
                        if (accept != 0) {
                            data_ov020_0228204c.unkA28 = player;
                            func_ov020_0222c098(player, 11, data_ov020_0227f858.unk8, 7);
                            data_ov020_0228204c.unkA1C = 1;
                            return 0;
                        }
                    }
                    data_ov020_0227f858.unk8++;
                } while (data_ov020_0227f858.unk8 < data_ov020_0228104c[player & 1].handCount);
            }
        }
        data_ov020_0227f858.unk4++;
        return 0;
    case 2:
        i = 0;
        if (i < data_ov020_02281058[player & 1].unk0) {
            do {
                id = data_ov020_0228104c[player & 1].hand[i].id;
                result = 0;
                switch (id) {
                case 0x127d:
                case 0x127e:
                case 0x127f:
                case 0x12a5:
                case 0x154a:
                    result = func_ov020_02246718(player,
                        data_ov020_0228104c[player & 1].hand[i].copyLow +
                            data_ov020_0228104c[player & 1].hand[i].copyHigh * 2, 1);
                    break;
                }
                if (result != 0 && func_ov020_0223c49c(player,
                        data_ov020_0228104c[player & 1].hand[i].copyLow +
                            data_ov020_0228104c[player & 1].hand[i].copyHigh * 2) != 0) {
                    data_ov020_0228204c.unkA28 = player;
                    func_ov020_0222c098(player, 11, i, 2);
                    data_ov020_0228204c.unkA1C = 1;
                    return 0;
                }
                i++;
            } while (i < data_ov020_0228104c[player & 1].handCount);
        }
        data_ov020_0227f858.unk4++;
        /* fall through */
    case 3:
        func_ov020_02220e5c(4, 0);
        return 1;
    }
    return 1;
}
