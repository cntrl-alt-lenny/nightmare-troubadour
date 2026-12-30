typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
    u16 unk4_0 : 5;
    u16 unk4_5 : 8;
    u16 unk4_13 : 3;
} Ov020Effect;

typedef struct {
    u8 pad0[0x4ac];
    int startState;
} UnkState;

typedef struct {
    int lifePoints;
    u8 pad4[0x7cc - 0x4];
} UnkPlayer;

typedef struct {
    u8 pad0[0x9b0];
    int turnPlayer;
    u8 pad9B4[0xa04 - 0x9b4];
    int dialogResult;
} Unk_0228204c;

extern int gOv020_PlayerTypes[];
extern UnkPlayer data_ov020_0228104c[];
extern UnkState data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;

extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern int Ov020_AskYesNo(int text);
extern void Ov020_QueueLoseLifePointsAsCost(int player, int amount);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int func_ov020_021eb778(Ov020Effect *effect) {
    char text[0x100];

    if (effect->event == 0x16) {
        switch (data_ov020_02280274.startState) {
        case 0:
            if (data_ov020_0228104c[effect->player & 1].lifePoints <= 1000) {
                return -1;
            }
            if (gOv020_PlayerTypes[effect->player] == 1) {
                data_ov020_0228204c.dialogResult = 1;
            } else {
                Ov020_FormatText(text, 0x48, Card_GetName(effect->id));
                Ov020_AskYesNo((int)text);
            }
            data_ov020_02280274.startState++;
            return 0;
        case 1:
            if (data_ov020_0228204c.dialogResult != 0) {
                Ov020_QueueLoseLifePointsAsCost(effect->player, 1000);
                Ov020_QueueAddPlayerEffect(effect->player, effect->id,
                    (u16)(((u8)((data_ov020_0228204c.turnPlayer == effect->player) + 1) << 4) | 1),
                    effect->unk4_5);
            }
            data_ov020_02280274.startState++;
            return 0;
        default:
            return -1;
        }
    }
    return 1;
}
