typedef unsigned int u32;
typedef unsigned char u8;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} UnkCard;

typedef struct {
    u8 pad0[0x14];
    u32 unk14;
    u8 pad18[0x3fc];
    UnkCard unk414[0xee];
} UnkPlayer;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

extern UnkPlayer data_ov020_0228104c[];
extern UnkCount data_ov020_02281060[];

extern int Card_IsMonster(int id);
extern void func_ov020_022222b8(int player, int loc, int idx);

void func_ov020_02227a28(int player) {
    u32 i = 0;
    UnkCard *card;
    int opponent = 1 - player;

    if (data_ov020_02281060[opponent & 1].unk0 > i) {
        card = data_ov020_0228104c[opponent & 1].unk414;
        do {
            if (Card_IsMonster(card->id)) {
                func_ov020_022222b8(opponent, 14, i);
            }
            i++;
            card++;
        } while (i < data_ov020_0228104c[opponent & 1].unk14);
    }
}
