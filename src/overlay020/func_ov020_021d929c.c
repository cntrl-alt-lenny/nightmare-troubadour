typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 13;
    u16 swapPlayer : 1;
    u16 unk2_15 : 1;
    u16 unk4_0 : 4;
    u16 trapsProtected : 1;
    u16 unk4_5 : 11;
} Ov020Effect;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x7cc];
} UnkPlayer;

typedef struct {
    UnkPlayer players[2];
    u32 unkF98;
    u32 unkF9C;
} Unk_0228104c;

extern Unk_0228104c data_ov020_0228104c;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_IsSlotUnaffectedByEffect(Ov020Effect *effect, int player, int slot);
extern int func_ov020_021c023c(Ov020Effect *card, int side, int slot, int check);
extern u32 Card_GetType(int id);

int func_ov020_021d929c(Ov020Effect *effect, int player, int slot, int destroys) {
    int id = func_ov020_021ca8b8(player, slot)->unk0;

    if (id == 0) {
        return 0;
    }
    if (data_ov020_0228104c.unkF9C & (1 << (slot + (player << 4)))) {
        return 0;
    }
    if (Ov020_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    if (destroys != 0) {
        if (func_ov020_021c023c(effect, player, slot, 0) == 0) {
            return 0;
        }
    }
    if (effect->trapsProtected && destroys != 0 &&
            player == 1 - (effect->player ^ effect->swapPlayer) &&
            slot >= 5 && Card_GetType(id) == 0x17) {
        if (id != 0x1258 || !((func_ov020_021ca8b8(player, slot)->unk14 >> 2) & 1)) {
            return 0;
        }
    }
    return 1;
}
