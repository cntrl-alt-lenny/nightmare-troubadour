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
} Unk_0228104c;

typedef struct {
    int player;
    int other;
    u8 pad8[0xa0 - 0x8];
    Unk_021ca8b8 unkA0[2];
} Ov020Battle;

extern Unk_0228104c data_ov020_0228104c;
extern Ov020Battle gOv020_Battle;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);

int func_ov020_021c3eac(int player) {
    int count = 0;
    int i;

    for (i = 0; i <= 10; i++) {
        if (func_ov020_021ca8b8(player, i)->unk0 != 0) {
            count++;
        }
    }
    if (data_ov020_0228104c.unkF98 & 1) {
        if (player == gOv020_Battle.player && gOv020_Battle.unkA0[0].unk0 != 0) {
            count++;
        }
        if (player == gOv020_Battle.other && gOv020_Battle.unkA0[1].unk0 != 0) {
            count++;
        }
    }
    return count;
}
