typedef unsigned int u32;
typedef unsigned char u8;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} UnkCard;

typedef struct {
    u8 pad0[0xc];
    u32 unkc;
    u32 unk10;
    u8 pad14[0x144];
    UnkCard unk158[0x50];
    UnkCard unk298[0x14d];
} UnkPlayer;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

extern UnkPlayer gOv020_Duel[];
extern UnkCount gOv020_HandCounts[];
extern UnkCount gOv020_Duel_DeckCount[];

extern int func_0202bb08(int id, int *out);
extern int Card_HasSameName(int first, int second);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForNamedHandOrDeckSummon(int player, int effectId, int filter) {
    int candidates[2] = {0, 0};
    u32 i;
    int id;

    switch (effectId) {
    case 0xfb6:
        candidates[0] = 0x146e;
        break;
    case 0x10e4:
        candidates[0] = 0xfe4;
        candidates[1] = 0xfe5;
        break;
    case 0x15e0:
        candidates[0] = 0xfa7;
        break;
    case 0x1642:
        candidates[0] = 0x1643;
        break;
    case 0x167e:
        candidates[0] = 0xfc9;
        break;
    case 0x17f5:
        func_0202bb08(filter, candidates);
        break;
    case 0x1817:
        candidates[0] = 0x181a;
        break;
    }

    i = 0;
    if (gOv020_HandCounts[player & 1].unk0 > i) {
        do {
            id = gOv020_Duel[player & 1].unk158[i].id;
            if (Card_HasSameName(candidates[0], id) || Card_HasSameName(candidates[1], id)) {
                Ov020_AddToCardList(player, 11, i);
            }
            i++;
        } while (i < gOv020_Duel[player & 1].unkc);
    }

    i = 0;
    if (gOv020_Duel_DeckCount[player & 1].unk0 > i) {
        do {
            id = gOv020_Duel[player & 1].unk298[i].id;
            if (Card_HasSameName(candidates[0], id) || Card_HasSameName(candidates[1], id)) {
                Ov020_AddToCardList(player, 13, i);
            }
            i++;
        } while (i < gOv020_Duel[player & 1].unk10);
    }
}
