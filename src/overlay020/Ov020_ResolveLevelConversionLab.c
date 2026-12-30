typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef int (*Ov020AiFilter)(int player, int area, int index);

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
} Unk_Card;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
    int unk4a4;
} UnkState;

typedef struct {
    u8 pad0[0xa34];
    int unka34;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x158];
    Unk_Card hand[0x19d];
} UnkPlayer;

typedef struct {
    u8 pad0[0x6c];
    u16 replyValues[2];
} Unk_02282a4c;

extern UnkState data_ov020_02280274;
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;
extern UnkPlayer data_ov020_0228104c[];
extern Unk_02282a4c data_ov020_02282a4c;

extern int Ov020_RunCanActivateTest(Ov020Effect *effect, Ov020Effect *context);
extern void func_ov020_0224dcf4(int player, int cardId, Ov020AiFilter filter);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_0222c5a4(Ov020AiFilter filter);
extern int func_ov020_0222c4dc(void);
extern void func_ov020_021daea0(int player, int copy);
extern void Ov020_RequestCardPrompt(int player, int effectId);
extern void func_ov020_021d4d9c(int player, Unk_Card *card, int a);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern int func_ov020_021fbca4(int player, int area, int filter);

int Ov020_ResolveLevelConversionLab(Ov020Effect *effect, Ov020Effect *previous) {
    int handIndex;
    int roll;
    int copy;
    Unk_Card *card;

    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        if (Ov020_RunCanActivateTest(effect, previous) == 0) {
            return 0;
        }
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224dcf4(effect->player, effect->id, func_ov020_021fbca4);
        } else {
            func_ov020_021b8a00(effect->player, 0x49);
            func_ov020_0222c5a4(func_ov020_021fbca4);
        }
        return 0x7f;
    case 0x7f:
        if (func_ov020_0222c4dc() == 0) {
            return 0x80;
        }
        handIndex = data_ov020_0228204c.unka34;
        data_ov020_02280274.unk4a4 = handIndex;
        card = &data_ov020_0228104c[effect->player & 1].hand[handIndex];
        func_ov020_021daea0(effect->player, card->unk0_22 * 2 + card->unk0_13);
        return 0x7e;
    case 0x7e:
        Ov020_RequestCardPrompt(effect->player, effect->slot);
        return 0x7d;
    case 0x7d:
        roll = data_ov020_02282a4c.replyValues[0];
        if (roll == 1) {
            func_ov020_021d4d9c(effect->player,
                    &data_ov020_0228104c[effect->player & 1].hand[data_ov020_02280274.unk4a4], 0);
        } else {
            card = &data_ov020_0228104c[effect->player & 1].hand[data_ov020_02280274.unk4a4];
            copy = card->unk0_22 * 2 + card->unk0_13;
            Ov020_QueueAddPlayerEffect(0, effect->id, 1, (u16)((u8)copy | ((u8)roll << 8)));
        }
        return 0;
    }
    return 0;
}
