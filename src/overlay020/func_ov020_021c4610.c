typedef unsigned char u8;
typedef unsigned int u32;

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

typedef struct {
    int player;
    int other;
    u8 pad8[0xa0 - 0x8];
    Unk_021ca8b8 unkA0[2];
} Ov020Battle;

typedef struct {
    u8 pad0[0x28];
} Unk_0227f948;

extern Unk_0228104c data_ov020_0228104c;
extern Ov020Battle gOv020_Battle;
extern Unk_0227f948 data_ov020_0227f948[];

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c491c(Unk_0227f948 *side);

int func_ov020_021c4610(int player, int cardId) {
    int slot;
    int count = 0;

    for (slot = 0; slot < 5; slot++) {
        int id = func_ov020_021ca8b8(player, slot)->unk0;

        if (id == cardId) {
            Unk_021ca8b8 *a = func_ov020_021ca8b8(player, slot);
            Unk_021ca8b8 *b = func_ov020_021ca8b8(player, slot);

            if (~((a->unk14 >> 1) & 1) & (b->unkC & ~((func_ov020_021ca8b8(player, slot)->unk14 >> 5) & 1))) {
                if ((data_ov020_0228104c.unkF9C & (1 << ((player << 4) + slot))) == 0) {
                    count++;
                }
            }
        }
    }
    if (data_ov020_0228104c.unkF98 & 1) {
        if (player == gOv020_Battle.player && gOv020_Battle.unkA0[0].unk0 == cardId) {
            if (func_ov020_021c491c(&data_ov020_0227f948[gOv020_Battle.player]) != 0) {
                count++;
            }
        }
        if (player == gOv020_Battle.other && gOv020_Battle.unkA0[1].unk0 == cardId) {
            if (func_ov020_021c491c(&data_ov020_0227f948[1 - gOv020_Battle.player]) != 0) {
                count++;
            }
        }
    }
    return count;
}
