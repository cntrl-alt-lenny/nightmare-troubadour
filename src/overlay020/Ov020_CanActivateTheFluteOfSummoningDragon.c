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
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u8 pad0[0xc];
    u32 handCount;
    u8 pad10[0x158 - 0x10];
    Ov020CardWord hand[(0x7cc - 0x158) / 4];
} UnkPlayer;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

extern UnkCount data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];

extern int Ov020_CanActivateSpecialSummonWithFreeZone(Ov020Effect *effect, Ov020Effect *unusedContext);
extern int Ov020_CountActiveCards(int id);
extern u32 Card_GetType(int id);
extern int func_0202af8c(int card);
extern int func_0202ab44(int card);

int Ov020_CanActivateTheFluteOfSummoningDragon(Ov020Effect *effect, Ov020Effect *context) {
    u32 i;
    int id;

    if (!Ov020_CanActivateSpecialSummonWithFreeZone(effect, context)) {
        return 0;
    }
    if (Ov020_CountActiveCards(0x128b) > 0) {
        i = 0;
        if (i < data_ov020_02281058[effect->player & 1].unk0) {
            do {
                id = data_ov020_0228104c[effect->player & 1].hand[i].id;
                if (Card_GetType(id) == 1 && !func_0202af8c(id) && func_0202ab44(id)) {
                    return 1;
                }
                i++;
            } while (i < data_ov020_0228104c[effect->player & 1].handCount);
        }
    }
    return 0;
}
