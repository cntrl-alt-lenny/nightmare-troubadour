#include "game/ov020_player_fields.h"
#include "game/ov020_duel.h"
#include "game/ov020_turn_view.h"

extern int Ov020_HasExodiaInHand(int player);
extern int func_ov020_021ba860(int player);
/* Callers pass a fourth argument that the definition does not take. */
extern int Ov020_SlotHasEffectKind(int player, int slot, int effectId, int value);
extern int Ov020_CountMonsters(int player);

int func_ov020_021ba6e4(int player) {
    if (data_ov020_02281078[player & 1].signedValue != 0) {
        return 1;
    }
    if (Ov020_HasExodiaInHand(player) != 0) {
        data_ov020_02281070[player & 1].signedValue = 1;
        return 1;
    }
    if (func_ov020_021ba860(player) != 0) {
        data_ov020_02281074[player & 1].signedValue = 1;
        return 1;
    }
    if (Ov020_SlotHasEffectKind(data_ov020_0228204c.turnPlayer, 0xb, 0x151e, 5) != 0) {
        data_ov020_0228107c[player & 1].signedValue = Ov020_CountMonsters(player) > 0;
        gOv020_Duel.over = 1;
        return data_ov020_0228107c[player & 1].signedValue;
    }
    if (Ov020_SlotHasEffectKind(player, 0xb, 0x169c, 1) != 0) {
        data_ov020_02281080[player & 1].signedValue = 1;
        return 1;
    }
    if (data_ov020_0228106c[(1 - player) & 1].signedValue != 0) {
        return 2;
    }
    return gOv020_Duel.players[(1 - player) & 1].lifePoints == 0;
}
