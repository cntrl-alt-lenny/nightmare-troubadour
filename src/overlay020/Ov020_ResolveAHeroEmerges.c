typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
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
    u8 pad0[0x158];
    Ov020CardWord unk158[80];
    u8 pad298[0x7cc - 0x298];
} UnkPlayer;

typedef struct {
    u8 pad0[0x4a0];
    int resolveResult;
} UnkState;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
    u16 unk6e;
} Unk_02282a4c;

extern UnkState data_ov020_02280274;
extern UnkCount data_ov020_02281058[];
extern Unk_02282a4c data_ov020_02282a4c;
extern UnkPlayer data_ov020_0228104c[];

extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern void func_ov020_02238e74(int player, int effectId, int value);
extern int Card_IsMonster(int id);
extern int func_0202af8c(int card);
extern int func_0202ab44(int id);
extern void func_ov020_022410f8(int player, Ov020CardWord *card, int faceUp, u32 sourceAndFlags);
extern void func_ov020_021d5394(int player, int handIndex, int opposing);

int Ov020_ResolveAHeroEmerges(Ov020Effect *effect) {
    int cardId;
    int handIndex;

    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        if (Ov020_CountFreeMonsterZones(effect->player) == 0) {
            return 0;
        }
        if (Ov020_CanSpecialSummon(effect->player) == 0) {
            return 0;
        }
        if (data_ov020_02281058[effect->player & 1].count == 0) {
            return 0;
        }
        func_ov020_02238e74(1 - effect->player, effect->id, 0);
        return 0x7f;
    case 0x7f:
        handIndex = data_ov020_02282a4c.unk6c;
        cardId = data_ov020_0228104c[effect->player & 1].unk158[handIndex].id;
        if (Card_IsMonster(cardId) != 0 && func_0202af8c(cardId) == 0 && func_0202ab44(cardId) != 0) {
            func_ov020_022410f8(effect->player,
                    &data_ov020_0228104c[effect->player & 1].unk158[handIndex], 1, 0);
        } else {
            func_ov020_021d5394(effect->player, handIndex, 0);
        }
        return 0;
    }
    return 0;
}
