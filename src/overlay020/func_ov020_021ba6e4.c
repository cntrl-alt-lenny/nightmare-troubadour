#include "game/ov020_shared.h"

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} UnkPlayer;

typedef struct {
    UnkPlayer players[2];
    u8 padF98[0xc];
    int unkFA4;
} Unk_0228104c;

extern Unk_0228104c data_ov020_0228104c;
extern Ov020PlayerCount data_ov020_0228106c[];
extern Ov020PlayerCount data_ov020_02281070[];
extern Ov020PlayerCount data_ov020_02281074[];
extern Ov020PlayerCount data_ov020_02281078[];
extern Ov020PlayerCount data_ov020_0228107c[];
extern Ov020PlayerCount data_ov020_02281080[];
extern Ov020DuelView data_ov020_0228204c;
extern int Ov020_HasExodiaInHand(int player);
extern int func_ov020_021ba860(int player);
/* Callers pass a fourth argument that the definition does not take. */
extern int func_ov020_021bc208(int player, int slot, int effectId, int value);
extern int Ov020_CountMonsters(int player);

int func_ov020_021ba6e4(int player) {
    if (data_ov020_02281078[player & 1].count != 0) {
        return 1;
    }
    if (Ov020_HasExodiaInHand(player) != 0) {
        data_ov020_02281070[player & 1].count = 1;
        return 1;
    }
    if (func_ov020_021ba860(player) != 0) {
        data_ov020_02281074[player & 1].count = 1;
        return 1;
    }
    if (func_ov020_021bc208(data_ov020_0228204c.turnPlayer, 0xb, 0x151e, 5) != 0) {
        data_ov020_0228107c[player & 1].count = Ov020_CountMonsters(player) > 0;
        data_ov020_0228104c.unkFA4 = 1;
        return data_ov020_0228107c[player & 1].count;
    }
    if (func_ov020_021bc208(player, 0xb, 0x169c, 1) != 0) {
        data_ov020_02281080[player & 1].count = 1;
        return 1;
    }
    if (data_ov020_0228106c[(1 - player) & 1].count != 0) {
        return 2;
    }
    return data_ov020_0228104c.players[(1 - player) & 1].unk0 == 0;
}
