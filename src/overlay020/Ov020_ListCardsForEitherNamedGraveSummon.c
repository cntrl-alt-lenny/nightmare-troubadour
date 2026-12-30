typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
} UnkCard;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} Unk_Player;

typedef struct {
    u8 pad0[0x14];
    u32 unk14;
    u8 pad18[0x3fc];
    UnkCard unk414[1];
    u8 pad418[0x3b4];
} UnkPlayer;

extern Unk_Player data_ov020_02281060[];
extern UnkPlayer data_ov020_0228104c[];

extern int Card_HasSameName(int first, int second);
extern void func_ov020_022222b8(int player, int loc, int idx);

void Ov020_ListCardsForEitherNamedGraveSummon(int player, int effectId) {
    int ids[2];
    u32 i;
    int j;
    UnkCard *card;
    UnkPlayer *owner;

    switch (effectId) {
    case 0x1294:
        ids[0] = 0x1291;
        ids[1] = 0x1293;
        break;
    case 0x1631:
        ids[0] = 0xfc9;
        ids[1] = 0x1377;
        break;
    }
    i = 0;
    if (data_ov020_02281060[player & 1].unk0 > i) {
        owner = &data_ov020_0228104c[player & 1];
        card = owner->unk414;
        do {
            for (j = 0; j < 2; j++) {
                if (Card_HasSameName(card->id, ids[j]) != 0) {
                    func_ov020_022222b8(player, 0xe, i);
                    break;
                }
            }
            i++;
            card++;
        } while (i < owner->unk14);
    }
}
