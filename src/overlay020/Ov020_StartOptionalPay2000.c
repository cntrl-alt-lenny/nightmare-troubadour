typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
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
    u8 pad0[0xa04];
    int dialogResult;
} Unk_0228204c;

extern int gOv020_PlayerTypes[];
extern UnkPlayer gOv020_Duel[];
extern UnkState gOv020_Chain;
extern Unk_0228204c data_ov020_0228204c;

extern int Ov020_AskYesNo(int text);
extern void Ov020_QueueLoseLifePointsAsCost(int player, int amount);

int Ov020_StartOptionalPay2000(Ov020Effect *effect) {
    int player = effect->player;

    if (gOv020_PlayerTypes[player] == 1) {
        return gOv020_Duel[player & 1].lifePoints >
            gOv020_Duel[(1 - player) & 1].lifePoints + 1000 ? 1 : -1;
    }
    switch (gOv020_Chain.startState) {
    case 0:
        Ov020_AskYesNo(0x1d);
        gOv020_Chain.startState++;
        break;
    case 1:
        if (data_ov020_0228204c.dialogResult == 0) {
            return -1;
        }
        Ov020_QueueLoseLifePointsAsCost(player, 2000);
        return 1;
    }
    return 0;
}
