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
    u8 pad0[0x4a0];
    int resolveResult;
} UnkState;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
} Unk_02282a4c;

typedef struct {
    u8 pad0[0xa04];
    int unkA04;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern Unk_02282a4c data_ov020_02282a4c;
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;

extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CountFreeMonsterZones(int player);
extern void Ov020_RequestCardPrompt(int player, int effectId);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern int Ov020_AskYesNo(int text);
extern void func_ov020_021b9ef0(int player, int mode, int card, int filter);
extern Ov020CardWord *Ov020_GetChosenListCard(void);
extern void func_ov020_022410f8(int player, Ov020CardWord *card, int faceUp, u32 sourceAndFlags);

int Ov020_ResolveAgido(Ov020Effect *effect) {
    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        if (Ov020_CanSpecialSummon(effect->player) == 0) {
            return 0;
        }
        if (Ov020_CountFreeMonsterZones(effect->player) == 0) {
            return 0;
        }
        Ov020_RequestCardPrompt(effect->player, effect->slot);
        return 0x7f;
    case 0x7f:
        if (Ov020_CountListableCards(effect->player, effect->id, data_ov020_02282a4c.unk6c) == 0) {
            return 0;
        }
        if (gOv020_PlayerTypes[effect->player] == 1) {
            data_ov020_0228204c.unkA04 = 1;
        } else {
            Ov020_AskYesNo(0x2f);
        }
        return 0x7e;
    case 0x7e:
        if (data_ov020_0228204c.unkA04 == 0) {
            return 0;
        }
        func_ov020_021b9ef0(effect->player, 6, effect->id, data_ov020_02282a4c.unk6c);
        return 0x7d;
    case 0x7d:
        func_ov020_022410f8(effect->player, Ov020_GetChosenListCard(), 1, 0x20);
        return 0;
    }
    return 0;
}
