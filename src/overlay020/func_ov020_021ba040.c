#include "game/ov020_duel_info.h"
#include "game/ov020_turn_view.h"

typedef int (*DuelStep)(void);
extern DuelStep data_ov020_0227de14[];

extern int func_ov020_021bb27c(void);
extern int func_ov020_021d2cac(void);

int func_ov020_021ba040(void) {
    if (data_ov020_0227de14[data_ov020_0228204c.duelStep] != 0) {
        if (data_ov020_0228204c.linked != 0) {
            if (func_ov020_021bb27c() == 0) {
                return 1;
            }
        }
        if (func_ov020_021d2cac() == 0) {
            if (data_ov020_0227de14[data_ov020_0228204c.duelStep]() != 0) {
                data_ov020_0228204c.duelStep++;
                data_ov020_0228204c.stepState = 0;
            }
        }
        return 0;
    }
    gOv020_DuelInfo.winner = data_ov020_0228204c.winner;
    return 1;
}
