#include "game/ov020_prediction.h"
#include "game/ov020_shared.h"

extern int func_ov020_022496a8(int player, int attacker, int arg2, Ov020AttackPrediction *out, int mandatory);

int func_ov020_02248f68(int player, int attackerSlot, int mandatory) {
    return data_ov020_0227f858.unk40 = func_ov020_022496a8(player, attackerSlot, 1, &data_ov020_0227f890, mandatory);
}
