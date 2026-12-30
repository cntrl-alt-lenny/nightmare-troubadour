#include "../game/ov020_duel_info.h"
#include "../game/ov020_turn_view.h"

typedef int (*DuelStep)(void);
extern DuelStep data_ov020_0227ba74[];

extern int func_ov020_021b91dc(void);
extern int func_ov020_021d0bf0(void);

int func_ov020_021b7fa0(void) {
    if (data_ov020_0227ba74[data_ov020_0227fc6c.duelStep] != 0) {
        if (data_ov020_0227fc6c.linked != 0) {
            if (func_ov020_021b91dc() == 0) {
                return 1;
            }
        }
        if (func_ov020_021d0bf0() == 0) {
            if (data_ov020_0227ba74[data_ov020_0227fc6c.duelStep]() != 0) {
                data_ov020_0227fc6c.duelStep++;
                data_ov020_0227fc6c.stepState = 0;
            }
        }
        return 0;
    }
    gOv020_DuelInfo.winner = data_ov020_0227fc6c.winner;
    return 1;
}
