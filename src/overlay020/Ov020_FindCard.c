typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    Ov020CardWord card;
    u32 pad4[2];
    int unkC;
    u16 unk10;
    u16 unk12;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0xc];
    u32 handCount;
    u32 deckCount;
    u32 graveCount;
    u32 extraCount;
    u32 removedCount;
    u8 pad20[0x138];
    Ov020CardWord hand[80];
    Ov020CardWord deck[80];
    Ov020CardWord extra[15];
    Ov020CardWord grave[95];
    Ov020CardWord removed[143];
} Ov020Player;

typedef struct {
    int player;
    int other;
    u8 pad8[0x14];
    int slot;
    int otherSlot;
} Ov020Battle;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern Ov020Player data_ov020_0228104c[];
extern Unk_021ca8b8 data_ov020_0227f9c0[];
extern Ov020Battle gOv020_Battle;

static inline u32 location(u8 player, u8 zone, u16 index) {
    u16 pos = player | (zone << 8);
    return pos | ((u32)index << 16);
}

u32 Ov020_FindCard(u32 copy) {
    int p;
    int j;

    for (p = 0; p < 2; p++) {
        for (j = 0; j <= 10; j++) {
            if (func_ov020_021ca8b8(p, j)->card.id != 0
                && copy == func_ov020_021ca8b8(p, j)->card.copyLow
                              + func_ov020_021ca8b8(p, j)->card.copyHigh * 2) {
                return location(p, j, 0);
            }
        }
    }
    for (p = 0; p < 2; p++) {
        for (j = 0; j < data_ov020_0228104c[p & 1].graveCount; j++) {
            if (copy == data_ov020_0228104c[p & 1].grave[j].copyLow
                            + data_ov020_0228104c[p & 1].grave[j].copyHigh * 2) {
                return location(p, 14, j);
            }
        }
        for (j = 0; j < data_ov020_0228104c[p & 1].removedCount; j++) {
            if (copy == data_ov020_0228104c[p & 1].removed[j].copyLow
                            + data_ov020_0228104c[p & 1].removed[j].copyHigh * 2) {
                return location(p, 15, j);
            }
        }
        for (j = 0; j < data_ov020_0228104c[p & 1].deckCount; j++) {
            if (copy == data_ov020_0228104c[p & 1].deck[j].copyLow
                            + data_ov020_0228104c[p & 1].deck[j].copyHigh * 2) {
                return location(p, 13, j);
            }
        }
        for (j = 0; j < data_ov020_0228104c[p & 1].extraCount; j++) {
            if (copy == data_ov020_0228104c[p & 1].extra[j].copyLow
                            + data_ov020_0228104c[p & 1].extra[j].copyHigh * 2) {
                return location(p, 12, j);
            }
        }
    }
    for (p = 0; p < 2; p++) {
        for (j = 0; j < data_ov020_0228104c[p & 1].handCount; j++) {
            if (copy == data_ov020_0228104c[p & 1].hand[j].copyLow
                            + data_ov020_0228104c[p & 1].hand[j].copyHigh * 2) {
                return location(p, 11, j);
            }
        }
    }
    for (p = 0; p < 2; p++) {
        if (copy == data_ov020_0227f9c0[p].card.copyLow
                        + data_ov020_0227f9c0[p].card.copyHigh * 2) {
            int player = p == 0 ? gOv020_Battle.player : gOv020_Battle.other;
            int zone = p == 0 ? gOv020_Battle.slot : gOv020_Battle.otherSlot;
            return location(player, zone, 0xffff);
        }
    }
    return 0x1000;
}
