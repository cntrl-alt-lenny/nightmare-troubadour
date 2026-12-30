typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u32 count;
    u8 pad4[0x7cc - 0x4];
} UnkCount;

typedef struct {
    u8 pad0[0xc];
    u32 unkC;
    u8 pad10[0x158 - 0x10];
    Ov020CardWord unk158[80];
    u8 pad298[0x7cc - 0x298];
} UnkPlayer;

extern UnkCount data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];

extern int Ov020_CanActivateSpecialSummonWithFreeZone(Ov020Effect *effect, Ov020Effect *unusedContext);
extern int Card_IsMonster(int id);
extern int func_ov020_021c9d80(int player, int cardId);

int Ov020_CanActivateSummonOneWithTwoNonMonsters(Ov020Effect *effect, Ov020Effect *context) {
    u32 i;
    int nonMonsters = 0;
    int summonable = 0;

    if (Ov020_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
        return 0;
    }
    i = 0;
    if (i < data_ov020_02281058[effect->player & 1].count) {
        do {
            Ov020CardWord *card = &data_ov020_0228104c[effect->player & 1].unk158[i];

            if (effect->copy != card->copyLow + card->copyHigh * 2) {
                int id = card->id;

                if (Card_IsMonster(id) != 0) {
                    if (func_ov020_021c9d80(effect->player, (u16)id) != 0) {
                        summonable++;
                    }
                } else {
                    nonMonsters++;
                }
            }
            i++;
        } while (i < data_ov020_0228104c[effect->player & 1].unkC);
    }
    if (summonable == 0) {
        return 0;
    }
    return nonMonsters >= 2;
}
