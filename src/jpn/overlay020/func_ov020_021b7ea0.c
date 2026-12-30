#include "../game/ov020_duel_info.h"
#include "../game/ov020_turn_view.h"

typedef int (*DuelStep)(void);
extern DuelStep data_ov020_0227b7d4[];

extern int func_ov020_021b9098(void);
extern int func_ov020_021d0a28(void);

int func_ov020_021b7ea0(void) {
    if (data_ov020_0227b7d4[data_ov020_0227f9cc.duelStep] != 0) {
        if (data_ov020_0227f9cc.linked != 0) {
            if (func_ov020_021b9098() == 0) {
                return 1;
            }
        }
        if (func_ov020_021d0a28() == 0) {
            if (data_ov020_0227b7d4[data_ov020_0227f9cc.duelStep]() != 0) {
                data_ov020_0227f9cc.duelStep++;
                data_ov020_0227f9cc.stepState = 0;
            }
        }
        return 0;
    }
    gOv020_DuelInfo.winner = data_ov020_0227f9cc.winner;
    return 1;
}
