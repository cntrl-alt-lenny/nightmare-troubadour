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
    u8 pad0[0x594];
    int unk594;
    u32 unk598;
    int unk59C;
    int unk5A0;
    int unk5A4[3];
    int unk5B0[3];
} UnkState;

extern UnkState data_ov020_02280274;
extern int Card_GetFrame(int id);
extern int Ov020_IsCardProhibited(int cardId, int copy);
extern int func_ov020_02218e3c(int fusionId);
extern void func_ov020_02218de4(void);
extern UnkCard *func_ov020_022189dc(int player);
extern void func_ov020_02218d20(int card);
extern int func_0202a3b0(int id);

int func_ov020_022188c0(int player, int fusionId) {
    UnkCard *card;
    int i;

    if (Card_GetFrame(fusionId) != 2) {
        return 0;
    }
    if (Ov020_IsCardProhibited(fusionId, -1) != 0) {
        return 0;
    }
    data_ov020_02280274.unk594 = fusionId;
    data_ov020_02280274.unk598 = func_ov020_02218e3c(fusionId);
    data_ov020_02280274.unk59C = 0;
    data_ov020_02280274.unk5A0 = 0;
    if (data_ov020_02280274.unk598 == 0) {
        return 0;
    }
    func_ov020_02218de4();
    for (i = 0; i < data_ov020_02280274.unk598; i++) {
        card = func_ov020_022189dc(player);
        if (card == 0) {
            return 0;
        }
        data_ov020_02280274.unk5B0[data_ov020_02280274.unk59C++] = card->player + card->index * 2;
        func_ov020_02218d20(card->id);
        if (func_0202a3b0(card->id) != 0) {
            data_ov020_02280274.unk5A0 = 1;
        }
    }
    return 1;
}
