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
} Ov020Effect;

typedef struct {
    u8 pad0[0x4ac];
    int startState;
} UnkState;

typedef struct {
    u8 pad0[0xa04];
    int dialogResult;
} Unk_0228204c;

extern int gOv020_PlayerTypes[];
extern UnkState data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;

extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern int Ov020_AskYesNo(int text);
extern void Ov020_QueueLoseLifePointsAsCost(int player, int amount);

int Ov020_StartOptionalPaymentExceptStandby(Ov020Effect *effect, struct Ov020Effect *arg) {
    char text[0x100];

    if (effect->event == 2) {
        return 1;
    }
    switch (data_ov020_02280274.startState) {
    case 0:
        if (gOv020_PlayerTypes[effect->player] == 1) {
            data_ov020_0228204c.dialogResult = 1;
        } else {
            Ov020_FormatText(text, 0xe4, Card_GetName(0x11cf));
            Ov020_AskYesNo((int)text);
        }
        data_ov020_02280274.startState++;
        return 0;
    case 1:
        if (data_ov020_0228204c.dialogResult == 0) {
            return -1;
        }
        Ov020_QueueLoseLifePointsAsCost(effect->player, 500);
        return 1;
    default:
        return 1;
    }
}
