typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} UnkCard;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} Unk_Player;

typedef struct {
    u8 pad0[0x1c];
    u32 unk1c;
    u8 pad20[0x570];
    UnkCard unk590[1];
    u8 pad594[0x178];
    u16 unk70c[1];
    u8 pad70e[0xbe];
} UnkPlayer;

extern Unk_Player gOv020_RemovedCounts[];
extern UnkPlayer gOv020_Duel[];

extern int Card_IsMonster(int id);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForMiracleDig(int player) {
    u32 i = 0;

    if (gOv020_RemovedCounts[player & 1].unk0 > i) {
        do {
            if (Card_IsMonster(gOv020_Duel[player & 1].unk590[i].id) != 0 &&
                (gOv020_Duel[player & 1].unk70c[i] & 0xff) != 0x80) {
                Ov020_AddToCardList(player, 15, i);
            }
            i++;
        } while (i < gOv020_Duel[player & 1].unk1c);
    }
}
