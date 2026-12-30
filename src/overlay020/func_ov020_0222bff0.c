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
    u8 pad0[0x298];
    UnkCard unk298[0x14d];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];

extern int func_ov020_021bfa10(int player, int cardId);
extern int func_ov020_0223c49c(int player, int copy);

int func_ov020_0222bff0(int player, int cardId) {
    UnkCard *card;
    int index = func_ov020_021bfa10(player, cardId);

    if (index < 0) {
        return 0;
    }
    card = &data_ov020_0228104c[player & 1].unk298[index];
    return func_ov020_0223c49c(player, card->unk0_13 + card->unk0_22 * 2);
}
