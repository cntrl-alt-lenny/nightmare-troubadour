typedef unsigned int u32;

typedef struct Ov020Effect Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} UnkCard;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    char pad0[0xc];
    u32 handCount;
    char pad10[0x148];
    UnkCard hand[1];
    char pad15C[0x670];
} UnkPlayer;

typedef struct {
    u32 count;
    char pad4[0x7c8];
} UnkCount;

extern UnkCount data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021f01f4(int player, int side, int slot, Ov020Effect *other);
extern int func_ov020_021f0114(int player, int index, Ov020Effect *other);
extern int func_ov020_02220750(int player, int id);

int func_ov020_022205f4(int player, int applyFilter) {
    int side;
    int slot;
    int id;
    UnkCard *card;
    UnkPlayer *row;
    u32 i;

    for (side = 0; side < 2; side++) {
        for (slot = 0; slot <= 10; slot++) {
            id = func_ov020_021ca8b8(side, slot)->unk0;
            if (id && func_ov020_021f01f4(player, side, slot, 0)) {
                if (!applyFilter || func_ov020_02220750(player, id)) {
                    return 1;
                }
            }
        }
    }
    i = 0;
    /* The count is loaded by its byte offset, which the row then shares. */
    if (i < *(u32 *)((char *)data_ov020_02281058 + (player & 1) * sizeof(UnkPlayer))) {
        row = &data_ov020_0228104c[player & 1];
        card = row->hand;
        do {
            id = card->id;
            if (func_ov020_021f0114(player, i, 0)) {
                if (!applyFilter || func_ov020_02220750(player, id)) {
                    return 1;
                }
            }
            i++;
            card++;
        } while (i < row->handCount);
    }
    return 0;
}
