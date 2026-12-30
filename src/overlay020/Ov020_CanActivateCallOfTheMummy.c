typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
} Ov020Effect;

typedef struct {
    u32 id : 13;
} UnkCard;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0xc];
    u32 unkC;
    u8 pad10[0x148];
    UnkCard unk158[(0x7cc - 0x158) / 4];
} UnkPlayer;

extern UnkCount data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];

extern int Ov020_CanActivateSpecialSummonWithFreeZone(Ov020Effect *effect, Ov020Effect *unusedContext);
extern int Ov020_CountMonsters(int player);
extern int Ov020_CanActivateOncePerTurn(Ov020Effect *effect, Ov020Effect *unusedContext);
extern u32 Card_GetType(int id);
extern int func_0202af8c(int card);
extern int func_0202ab44(int id);

int Ov020_CanActivateCallOfTheMummy(Ov020Effect *effect, Ov020Effect *context) {
    u32 i;

    if (Ov020_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
        return 0;
    }
    if (Ov020_CountMonsters(effect->player) != 0) {
        return 0;
    }
    if (Ov020_CanActivateOncePerTurn(effect, context) == 0) {
        return 0;
    }
    i = 0;
    if (i < data_ov020_02281058[effect->player & 1].unk0) {
        do {
            int id = data_ov020_0228104c[effect->player & 1].unk158[i].id;

            if (Card_GetType(id) == 2 && func_0202af8c(id) == 0 && func_0202ab44(id) != 0) {
                return 1;
            }
            i++;
        } while (i < data_ov020_0228104c[effect->player & 1].unkC);
    }
    return 0;
}
