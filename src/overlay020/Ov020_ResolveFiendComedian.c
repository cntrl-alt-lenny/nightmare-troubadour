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
    u8 pad0[0x4a0];
    int resolveResult;
} UnkState;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} UnkCard;

typedef struct {
    int graveCount;
    u8 pad4[0x7c8];
} Unk_Player;

typedef struct {
    u8 pad0[0x414];
    UnkCard grave[0xee];
} UnkPlayer;

typedef struct {
    u8 pad0[0xa04];
    int dialogResult;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x6c];
    u16 replyValues[2];
} Unk_02282a4c;

extern UnkState data_ov020_02280274;
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;
extern Unk_02282a4c data_ov020_02282a4c;
extern Unk_Player data_ov020_02281060[];
extern UnkPlayer data_ov020_0228104c[];

extern int func_ov020_0222b798(Ov020Effect *effect, Ov020Effect *previous);
extern unsigned int Ov020_Random(unsigned int upperBound);
extern int Ov020_AskForCoinChoice(int text);
extern void func_ov020_02238c34(int player, int slot, int count, int prediction);
extern void Ov020_BeginEventGroup(void);
extern void func_ov020_021d4874(int player, UnkCard *card, int opposing);
extern void Ov020_SendDeckTopToGrave(int player, int count, int opposingEffect);
extern void Ov020_EndEventGroup(void);

int Ov020_ResolveFiendComedian(Ov020Effect *effect, Ov020Effect *previous) {
    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        if (func_ov020_0222b798(effect, previous) == 0) {
            return 0;
        }
        if (gOv020_PlayerTypes[effect->player] == 1) {
            data_ov020_0228204c.dialogResult = Ov020_Random(2);
        } else {
            Ov020_AskForCoinChoice(0x38);
        }
        return 0x7f;
    case 0x7f:
        func_ov020_02238c34(effect->player, effect->slot, 1, data_ov020_0228204c.dialogResult == 0);
        return 0x7e;
    case 0x7e:
        Ov020_BeginEventGroup();
        return 0x7d;
    case 0x7d:
        if (data_ov020_02282a4c.replyValues[1] != 0) {
            int side = 1 - effect->player;
            int count = data_ov020_02281060[side & 1].graveCount;
            if (count != 0) {
                func_ov020_021d4874(side, &data_ov020_0228104c[side & 1].grave[count - 1], 1);
                return 0x7d;
            }
        } else {
            int side = effect->player;
            Ov020_SendDeckTopToGrave(side, data_ov020_02281060[(1 - side) & 1].graveCount, 0);
        }
        return 0x7c;
    case 0x7c:
        Ov020_EndEventGroup();
        return 0;
    }
    return 0;
}
