typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 4;
    u16 unk4 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} Ov020CardWord;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0xc];
    u32 unkC;
    u8 pad10[0x158 - 0x10];
    Ov020CardWord unk158[(0x7cc - 0x158) / 4];
} UnkPlayer;

extern UnkCount data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];

extern int Ov020_CanSpecialSummon(int player);
extern int func_ov020_021bdd4c(int player, int idx);
extern int Ov020_CountActiveCards(int id);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Card_IsToken(int id);
extern u32 Card_GetType(int id);

int Ov020_CanActivateManticoreOfDarkness(Ov020Effect *effect) {
    int i;
    int id;

    if (Ov020_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    if (func_ov020_021bdd4c(effect->player, effect->copy) < 0) {
        return 0;
    }
    if (Ov020_CountActiveCards(0x1332) > 0) {
        return 0;
    }
    for (i = 0; i <= 4; i++) {
        id = func_ov020_021ca8b8(effect->player, i)->unk0;
        if (Card_IsToken(id) != 0) {
            return 0;
        }
        switch (Card_GetType(id)) {
        case 11:
        case 12:
        case 16:
            return 1;
        }
    }
    i = 0;
    if (i < data_ov020_02281058[effect->player & 1].unk0) {
        do {
            id = data_ov020_0228104c[effect->player & 1].unk158[i].id;
            if (Card_IsToken(id) != 0) {
                return 0;
            }
            switch (Card_GetType(id)) {
            case 11:
            case 12:
            case 16:
                return 1;
            }
            i++;
        } while (i < data_ov020_0228104c[effect->player & 1].unkC);
    }
    return 0;
}
