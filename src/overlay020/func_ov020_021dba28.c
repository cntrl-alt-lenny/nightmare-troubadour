typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} CardWord;

typedef struct {
    u32 count;
    char pad4[0x7c8];
} UnkCount;

typedef struct {
    char pad0[0x10];
    u32 unk10;
    char pad14[0x284];
    CardWord unk298[0x14d];
} UnkPlayer;

extern UnkCount data_ov020_0228105c[];
extern UnkPlayer data_ov020_0228104c[];
extern int Card_HasSameName(int first, int second);
extern void func_ov020_021d4654(int sourcePlayer, int area, int copy, int targetPlayer, int slot, int faceUp, int battlePosition);

int func_ov020_021dba28(int player, int cardId, int slot) {
    u32 i;
    int side = player & 1;

    i = 0;
    if (i < data_ov020_0228105c[side].count) {
        do {
            if (Card_HasSameName(data_ov020_0228104c[side].unk298[i].id, cardId) != 0) {
                func_ov020_021d4654(player, 13,
                        data_ov020_0228104c[side].unk298[i].player + data_ov020_0228104c[side].unk298[i].index * 2,
                        player, slot, 1, 0);
                return 1;
            }
            i++;
        } while (i < data_ov020_0228104c[side].unk10);
    }
    return 0;
}
