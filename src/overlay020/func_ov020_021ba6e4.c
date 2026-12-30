typedef unsigned char u8;

typedef struct {
    u8 pad0[0x9b0];
    int unk9B0;
} Unk_0228204c;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} UnkPlayerField;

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
extern UnkPlayerField data_ov020_0228106c[];
extern UnkPlayerField data_ov020_02281070[];
extern UnkPlayerField data_ov020_02281074[];
extern UnkPlayerField data_ov020_02281078[];
extern UnkPlayerField data_ov020_0228107c[];
extern UnkPlayerField data_ov020_02281080[];
extern Unk_0228204c data_ov020_0228204c;
extern int Ov020_HasExodiaInHand(int player);
extern int func_ov020_021ba860(int player);
/* Callers pass a fourth argument that the definition does not take. */
extern int func_ov020_021bc208(int player, int slot, int effectId, int value);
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
    if (func_ov020_021bc208(data_ov020_0228204c.unk9B0, 0xb, 0x151e, 5) != 0) {
        data_ov020_0228107c[player & 1].unk0 = Ov020_CountMonsters(player) > 0;
        data_ov020_0228104c.unkFA4 = 1;
        return data_ov020_0228107c[player & 1].unk0;
    }
    if (func_ov020_021bc208(player, 0xb, 0x169c, 1) != 0) {
        data_ov020_02281080[player & 1].unk0 = 1;
        return 1;
    }
    if (data_ov020_0228106c[(1 - player) & 1].unk0 != 0) {
        return 2;
    }
    return data_ov020_0228104c.players[(1 - player) & 1].unk0 == 0;
}
