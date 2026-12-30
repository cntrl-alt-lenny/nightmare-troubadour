#include "../game/ov020_player_fields.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_HasExodiaInHand(int player);
extern int func_ov020_021b87c0(int player);
extern int Ov020_SlotHasEffectKind(int player, int slot, int effectId, int kind);
extern int Ov020_CountMonsters(int player);

int func_ov020_021b8644(int player) {
    if (data_ov020_0227ec98[player & 1].value != 0) {
        return 1;
    }
    if (Ov020_HasExodiaInHand(player) != 0) {
        data_ov020_0227ec90[player & 1].value = 1;
        return 1;
    }
    if (func_ov020_021b87c0(player) != 0) {
        data_ov020_0227ec94[player & 1].value = 1;
        return 1;
    }
    if (Ov020_SlotHasEffectKind(data_ov020_0227fc6c.turnPlayer, 0xb, 0x151e, 5) != 0) {
        data_ov020_0227ec9c[player & 1].value = Ov020_CountMonsters(player) > 0;
        gOv020_Duel.over = 1;
        return data_ov020_0227ec9c[player & 1].value;
    }
    if (Ov020_SlotHasEffectKind(player, 0xb, 0x169c, 1) != 0) {
        data_ov020_0227eca0[player & 1].value = 1;
        return 1;
    }
    if (data_ov020_0227ec8c[(1 - player) & 1].value != 0) {
        return 2;
    }
    return gOv020_Duel.players[(1 - player) & 1].lifePoints == 0;
}
