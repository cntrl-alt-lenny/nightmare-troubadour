typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 unk0_0 : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
} UnkCard;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0xc];
    u32 unkC;
    u8 pad10[0x148];
    UnkCard unk158[(0x7cc - 0x158) / 4];
} UnkPlayer;

extern UnkCount data_ov020_02281058[];
extern UnkPlayer gOv020_Duel[];

extern int Card_IsMonster(int id);
extern int func_ov020_021c6078(int player, int card);

int func_ov020_02221fd4(int player, int id) {
    int total = 0;
    u32 i = 0;

    if (i < data_ov020_02281058[player & 1].unk0) {
        do {
            int cardId = gOv020_Duel[player & 1].unk158[i].unk0_0;

            if (Card_IsMonster(cardId)) {
                if (cardId == id) {
                    id = -1;
                } else {
                    total += func_ov020_021c6078(player, gOv020_Duel[player & 1].unk158[i].unk0_22 * 2 +
                                                             gOv020_Duel[player & 1].unk158[i].unk0_13);
                }
            }
            i++;
        } while (i < gOv020_Duel[player & 1].unkC);
    }
    return total;
}
