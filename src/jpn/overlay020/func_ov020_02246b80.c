#include "../game/ov020_prediction.h"
#include "../game/ov020_shared.h"

extern int func_ov020_022472c0(int player, int attacker, int arg2, Ov020AttackPrediction *out, int mandatory);

int func_ov020_02246b80(int player, int attackerSlot, int mandatory) {
    return data_ov020_0227d1d8.unk40 = func_ov020_022472c0(player, attackerSlot, 1, &data_ov020_0227d210, mandatory);
}
