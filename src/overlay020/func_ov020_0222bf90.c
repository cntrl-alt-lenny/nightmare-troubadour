typedef unsigned int u32;
typedef unsigned char u8;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
} UnkCard;

typedef struct {
    u8 pad0[0x3d8];
    UnkCard unk3D8[0xfd];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];

extern int func_ov020_021bf980(int player, int cardId);
extern int func_ov020_0223c49c(int player, int copy);

int func_ov020_0222bf90(int player, int cardId) {
    int index = func_ov020_021bf980(player, cardId);
    UnkCard *card;

    if (index < 0) {
        return 0;
    }
    card = &data_ov020_0228104c[player & 1].unk3D8[index];
    return func_ov020_0223c49c(player, card->unk0_22 * 2 + card->unk0_13);
}
