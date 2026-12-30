#include "../game/ov020_rewards.h"
#include "../game/main_shared.h"
#include "../game/ov020_duel_info.h"
#include "../game/ov020_turn_view.h"
#include "../game/shared_scene.h"

extern short data_ov020_0227b4bc[][2];
extern short data_ov020_0227b5bc[];

extern unsigned int func_02012d78(int level);
extern int func_ov020_02261a98(int bonus);
extern int func_02011f58(const DeckCards *deck);
extern int func_ov020_022607b0(int bonus);

int func_ov020_0225dd24(Ov020Rewards *rewards, int kind) {
    int i;
    int sum;

    switch (kind) {
    case 1:
        if (gSharedState.fieldBackground == 15) {
            return 0;
        }
    case 10:
        if (gOv020_DuelInfo.winner == 1 && data_ov020_0227fc6c.puzzle == 0) {
            return func_02012d78(gSharedState.unkb90[0]);
        }
        return 0;
    case 2:
        return 0;
    case 3:
        return data_ov020_0227fc6c.puzzle != 0 ? gSharedState.unkb90[0] * 50 : 0;
    case 5:
        if (gOv020_DuelInfo.winner != 3) {
            return 0;
        }
        return (int)func_02012d78(gSharedState.unkb90[0]) / 2;
    case 9:
        return rewards->unk8 * data_ov020_0227b4bc[6][1];
    case 0x5b:
        sum = 0;
        for (i = 0; i < rewards->unk20; i++) {
            if (func_ov020_02261a98(rewards->unk84[i] - 3)) {
                sum++;
            }
        }
        return sum * data_ov020_0227b5bc[49];
    case 0x5c:
        if (data_ov020_0227fc6c.linked == 0) {
            return rewards->unk48;
        }
        return rewards->unk48 * func_02011f58((const DeckCards *)&data_020934c0[gOv020_DuelInfo.localPlayer]) / 100;
    default:
        return func_ov020_022607b0(kind - 3);
    }
}
