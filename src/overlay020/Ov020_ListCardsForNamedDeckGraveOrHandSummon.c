typedef unsigned char u8;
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
    u8 pad0[0xc];
    u32 unkc;
    u32 unk10;
    u32 unk14;
    u8 pad18[0x140];
    UnkCard unk158[0x50];
    UnkCard unk298[0x5f];
    UnkCard unk414[0xee];
} UnkPlayer;

extern Unk_Player data_ov020_02281058[];
extern Unk_Player data_ov020_0228105c[];
extern Unk_Player data_ov020_02281060[];
extern UnkPlayer data_ov020_0228104c[];

extern int Card_HasSameName(int first, int second);
extern int Ov020_CountActiveCards(int id);
extern void func_ov020_022222b8(int player, int loc, int idx);

void Ov020_ListCardsForNamedDeckGraveOrHandSummon(int player, int effectId) {
    u32 i;
    int id; /* Not set for any other effect. */

    switch (effectId) {
    case 0x1610:
        id = 0x1377;
        break;
    case 0x1611:
        id = 0xfc9;
        break;
    case 0x167d:
        id = 0x167c;
        break;
    case 0x1713:
        id = 0x16f8;
        break;
    }
    i = 0;
    if (i < data_ov020_0228105c[player & 1].unk0) {
        do {
            if (Card_HasSameName(data_ov020_0228104c[player & 1].unk298[i].id, id) != 0) {
                func_ov020_022222b8(player, 13, i);
            }
            i++;
        } while (i < data_ov020_0228104c[player & 1].unk10);
    }
    if (Ov020_CountActiveCards(0x159d) == 0) {
        i = 0;
        if (i < data_ov020_02281060[player & 1].unk0) {
            do {
                if (Card_HasSameName(data_ov020_0228104c[player & 1].unk414[i].id, id) != 0) {
                    func_ov020_022222b8(player, 14, i);
                }
                i++;
            } while (i < data_ov020_0228104c[player & 1].unk14);
        }
    }
    i = 0;
    if (i < data_ov020_02281058[player & 1].unk0) {
        do {
            if (Card_HasSameName(data_ov020_0228104c[player & 1].unk158[i].id, id) != 0) {
                func_ov020_022222b8(player, 11, i);
            }
            i++;
        } while (i < data_ov020_0228104c[player & 1].unkc);
    }
}
