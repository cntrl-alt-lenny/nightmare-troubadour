#include "game/ov020_duel.h"
#include "game/ov020_turn_view.h"

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} UnkPlayerField;

extern UnkPlayerField data_ov020_0228106c[];
extern UnkPlayerField data_ov020_02281070[];
extern UnkPlayerField data_ov020_02281074[];
extern UnkPlayerField data_ov020_02281078[];
extern UnkPlayerField data_ov020_0228107c[];
extern UnkPlayerField data_ov020_02281080[];
extern int Ov020_HasExodiaInHand(int player);
extern int func_ov020_021ba860(int player);
/* Callers pass a fourth argument that the definition does not take. */
extern int Ov020_SlotHasEffectKind(int player, int slot, int effectId, int value);
extern int Ov020_CountMonsters(int player);

int func_ov020_021ba6e4(int player) {
    if (data_ov020_02281078[player & 1].unk0 != 0) {
        return 1;
    }
    if (Ov020_HasExodiaInHand(player) != 0) {
        data_ov020_02281070[player & 1].unk0 = 1;
        return 1;
    }
    if (func_ov020_021ba860(player) != 0) {
        data_ov020_02281074[player & 1].unk0 = 1;
        return 1;
    }
    if (Ov020_SlotHasEffectKind(data_ov020_0228204c.turnPlayer, 0xb, 0x151e, 5) != 0) {
        data_ov020_0228107c[player & 1].unk0 = Ov020_CountMonsters(player) > 0;
        gOv020_Duel.over = 1;
        return data_ov020_0228107c[player & 1].unk0;
    }
    if (Ov020_SlotHasEffectKind(player, 0xb, 0x169c, 1) != 0) {
        data_ov020_02281080[player & 1].unk0 = 1;
        return 1;
    }
    if (data_ov020_0228106c[(1 - player) & 1].unk0 != 0) {
        return 2;
    }
    return gOv020_Duel.players[(1 - player) & 1].lifePoints == 0;
}
