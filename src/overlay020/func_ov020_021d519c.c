typedef unsigned int u32;
typedef unsigned char u8;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} UnkCard;

typedef struct {
    u8 pad0[0x158];
    UnkCard unk158[0x19d];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];

extern void func_ov020_021d4d9c(int player, UnkCard *card, int a);
extern u32 Card_GetType(int id);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

void func_ov020_021d519c(int player, int index) {
    UnkCard *cards = data_ov020_0228104c[player & 1].unk158;

    func_ov020_021d4d9c(player, &cards[index], 0);
    if (Card_GetType(cards[index].id) == 1) {
        Ov020_QueueAddPlayerEffect(player, 0x14e2, 2, 0);
    }
}
