typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} UnkCard;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} Unk_Player;

typedef struct {
    u8 pad0[0x14];
    u32 unk14;
    u8 pad18[0x414 - 0x18];
    UnkCard unk414[0xee];
} UnkPlayer;

extern Unk_Player data_ov020_02281060[];
extern UnkPlayer data_ov020_0228104c[];

extern int func_ov020_021c5168(int player, int owner, int idx);
extern void func_ov020_022222b8(int player, int loc, int idx);

/* The second parameter is not used. */
void Ov020_ListCardsForOtherGraveSkullServants(int player, int unused, int card) {
    u32 i = 0;

    if (data_ov020_02281060[player & 1].unk0 > i) {
        do {
            if ((data_ov020_0228104c[player & 1].unk414[i].id == 0xfbe ||
                    data_ov020_0228104c[player & 1].unk414[i].id == 0x18c5) &&
                    card != data_ov020_0228104c[player & 1].unk414[i].player +
                            data_ov020_0228104c[player & 1].unk414[i].index * 2 &&
                    func_ov020_021c5168(player, player, i) != 0) {
                func_ov020_022222b8(player, 14, i);
            }
            i++;
        } while (i < data_ov020_0228104c[player & 1].unk14);
    }
}
