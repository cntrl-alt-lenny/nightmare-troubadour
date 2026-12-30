#include "game/ov020_duel_info.h"
#include "game/ov020_turn_view.h"
#include "game/shared_scene.h"

typedef struct {
    u32 unk0;
    int unk4;
    char pad8[0xe0];
} UnkOv022Deck;

typedef struct {
    char pad0[8];
    int unk8;
    char padc[0x14];
    int unk20;
    char pad24[0x24];
    int unk48;
    char pad4c[0x38];
    u16 unk84[];
} Ov020Rewards;

extern short data_ov020_0227d84c[];
extern short data_ov020_0227d94c[];
extern UnkOv022Deck data_02094d80[2];

extern int func_02012f38(int level);
extern int func_ov020_02263db0(int bonus);
extern int func_02012118(UnkOv022Deck *deck);
extern int func_ov020_02262ac8(int bonus);

int func_ov020_02260038(Ov020Rewards *rewards, int kind) {
    int i;
    int sum;

    switch (kind) {
    case 1:
        if (gSharedState.fieldBackground == 15) {
            return 0;
        }
    case 10:
        if (gOv020_DuelInfo.winner == 1 && data_ov020_0228204c.puzzle == 0) {
            return func_02012f38(gSharedState.unkb90[0]);
        }
        return 0;
    case 2:
        return 0;
    case 3:
        return data_ov020_0228204c.puzzle != 0 ? gSharedState.unkb90[0] * 50 : 0;
    case 5:
        if (gOv020_DuelInfo.winner != 3) {
            return 0;
        }
        return func_02012f38(gSharedState.unkb90[0]) / 2;
    case 9:
        return rewards->unk8 * data_ov020_0227d84c[13];
    case 0x5b:
        sum = 0;
        for (i = 0; i < rewards->unk20; i++) {
            if (func_ov020_02263db0(rewards->unk84[i] - 3)) {
                sum++;
            }
        }
        return sum * data_ov020_0227d94c[49];
    case 0x5c:
        if (data_ov020_0228204c.linked == 0) {
            return rewards->unk48;
        }
        return rewards->unk48 * func_02012118(&data_02094d80[gOv020_DuelInfo.localPlayer]) / 100;
    default:
        return func_ov020_02262ac8(kind - 3);
    }
}
