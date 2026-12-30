typedef unsigned int u32;
typedef unsigned char u8;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} UnkCard;

typedef struct {
    u8 pad0[0x10];
    u32 unk10;
    u8 pad14[0x284];
    UnkCard unk298[0x14d];
} UnkPlayer;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

extern UnkPlayer data_ov020_0228104c[];
extern UnkCount data_ov020_0228105c[];

extern int Card_HasSameName(int first, int second);
extern void func_ov020_022222b8(int player, int loc, int idx);

void Ov020_ListCardsForNamedDeckSearch(int player, int effectId) {
    u32 i;
    int name; /* stays unset for any other effect, as in the original */
    UnkCard *card;

    switch (effectId) {
    case 0x1308:
        name = 0x12e5;
        break;
    case 0x114f:
        name = 0x114f;
        break;
    case 0x1293:
        name = 0x1291;
        break;
    case 0x1626:
        name = 0x1626;
        break;
    case 0x139d:
        name = 0xfe4;
        break;
    case 0x1807:
        name = 0x180b;
        break;
    case 0x180b:
        name = 0x180c;
        break;
    case 0x180c:
        name = 0x1807;
        break;
    }
    i = 0;
    if (data_ov020_0228105c[player & 1].unk0 > i) {
        card = data_ov020_0228104c[player & 1].unk298;
        do {
            if (Card_HasSameName(card->id, name)) {
                func_ov020_022222b8(player, 13, i);
            }
            i++;
            card++;
        } while (i < data_ov020_0228104c[player & 1].unk10);
    }
}
