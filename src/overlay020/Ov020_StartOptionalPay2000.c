#include "game/ov020_shared.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020EffectView;

typedef struct {
    int lifePoints;
    u8 pad4[0x7cc - 0x4];
} UnkPlayer;

extern int gOv020_PlayerTypes[];
extern UnkPlayer data_ov020_0228104c[];
extern Ov020_02280274 data_ov020_02280274;
extern Ov020DuelView data_ov020_0228204c;

extern int Ov020_AskYesNo(int text);
extern void Ov020_QueueLoseLifePointsAsCost(int player, int amount);

int Ov020_StartOptionalPay2000(Ov020EffectView *effect) {
    int player = effect->player;

    if (gOv020_PlayerTypes[player] == 1) {
        return data_ov020_0228104c[player & 1].lifePoints >
            data_ov020_0228104c[(1 - player) & 1].lifePoints + 1000 ? 1 : -1;
    }
    switch (data_ov020_02280274.startState) {
    case 0:
        Ov020_AskYesNo(0x1d);
        data_ov020_02280274.startState++;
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
