#include "game/main_shared.h"
#include "game/ov020_shared.h"
#include "game/shared_scene.h"

typedef struct {
    int randomSeed;
    int localPlayer;
    char pad8[0x1dc];
    int unk1e4;
} Ov020DuelInfo;

typedef struct {
    char pad0[8];
    int unk8;
    char padc[0x14];
    int unk20;
    char pad24[0x24];
    int unk48;
    char pad4c[0x38];
    u16 unk84[]; /* unk20 entries */
} Ov020Rewards;

extern Ov020DuelInfo gOv020_DuelInfo;
extern Ov020DuelView data_ov020_0228204c;
extern short data_ov020_0227d84c[];
extern short data_ov020_0227d94c[];
extern Main_02094d80 data_02094d80[2];

extern int func_02012f38(int level);
extern int func_ov020_02263db0(int bonus);
extern int func_02012118(void *deck);
extern int func_ov020_02262ac8(int bonus);

int func_ov020_02260038(Ov020Rewards *rewards, int kind) {
    int i;
    int sum;

    switch (kind) {
    case 1:
        if (gSharedState.step == 15) {
            return 0;
        }
    case 10:
        if (gOv020_DuelInfo.unk1e4 == 1 && data_ov020_0228204c.unk9C4 == 0) {
            return func_02012f38(gSharedState.gameNumber);
        }
        return 0;
    case 2:
        return 0;
    case 3:
        return data_ov020_0228204c.unk9C4 != 0 ? gSharedState.gameNumber * 50 : 0;
    case 5:
        if (gOv020_DuelInfo.unk1e4 != 3) {
            return 0;
        }
        return func_02012f38(gSharedState.gameNumber) / 2;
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
