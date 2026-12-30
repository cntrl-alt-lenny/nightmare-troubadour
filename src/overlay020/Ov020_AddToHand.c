typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0x158];
    Ov020CardWord hand[(0x7cc - 0x158) / 4];
} UnkPlayer;

extern UnkCount gOv020_HandCounts[];
extern UnkPlayer gOv020_Duel[];
extern int Card_IsToken(int id);
extern int Card_GetFrame(int id);
extern void Ov020_AddToExtraDeck(int player, const Ov020CardWord *card);
extern void Ov020_CopyCardWord(Ov020CardWord *dst, const Ov020CardWord *src);

void Ov020_AddToHand(int player, const Ov020CardWord *card) {
    u32 *count = &gOv020_HandCounts[player & 1].unk0;
    Ov020CardWord *end = &gOv020_Duel[player & 1].hand[*count];

    if (card->id == 0) {
        return;
    }
    if (Card_IsToken(card->id) != 0) {
        return;
    }
    if (Card_GetFrame(card->id) == 2) {
        Ov020_AddToExtraDeck(card->player, card);
    } else {
        Ov020_CopyCardWord(end, card);
        (*count)++;
    }
}
