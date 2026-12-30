#include "../game/ov020_player_fields.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_HasExodiaInHand(int player);
extern int func_ov020_021b867c(int player);
extern int Ov020_SlotHasEffectKind(int player, int slot, int effectId, int kind);
extern int func_ov020_021c1c68(int player);

int func_ov020_021b8500(int player) {
    if (data_ov020_0227e9f8[player & 1].value != 0) {
        return 1;
    }
    if (Ov020_HasExodiaInHand(player) != 0) {
        data_ov020_0227e9f0[player & 1].value = 1;
        return 1;
    }
    if (func_ov020_021b867c(player) != 0) {
        data_ov020_0227e9f4[player & 1].value = 1;
        return 1;
    }
    if (Ov020_SlotHasEffectKind(data_ov020_0227f9cc.turnPlayer, 0xb, 0x151e, 5) != 0) {
        data_ov020_0227e9fc[player & 1].value = func_ov020_021c1c68(player) > 0;
        gOv020_Duel.over = 1;
        return data_ov020_0227e9fc[player & 1].value;
    }
    if (Ov020_SlotHasEffectKind(player, 0xb, 0x169c, 1) != 0) {
        data_ov020_0227ea00[player & 1].value = 1;
        return 1;
    }
    if (data_ov020_0227e9ec[(1 - player) & 1].value != 0) {
        return 2;
    }
    return gOv020_Duel.players[(1 - player) & 1].lifePoints == 0;
}
