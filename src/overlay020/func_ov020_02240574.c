typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 player : 1;
    u32 slot : 5;
    u32 faceUp : 1;
    u32 position : 2;
    u32 card : 15;
    u32 copy : 8;
    u8 pad4[0x15 - 4];
    u8 unk15;
} Ov020Summon;

extern Ov020Summon data_ov020_0227f840;
extern int func_ov020_021c6c50(int player, int slot);
extern int func_ov020_021c63d4(int a, int b, int c);
extern u32 Card_GetAttribute(int id);

int func_ov020_02240574(int player, int area, int index) {
    u32 card;
    int slot;
    int match;

    if (player != data_ov020_0227f840.player) {
        return 0;
    }
    slot = area + index;
    if (slot > 4) {
        return 0;
    }
    card = data_ov020_0227f840.card;
    switch (card) {
    case 0x1466:
        match = func_ov020_021c6c50(player, slot) == 3;
        break;
    case 0x16c9:
    case 0x16cb:
    case 0x16e4:
        match = func_ov020_021c63d4(player, slot, data_ov020_0227f840.unk15 ? 2 : 1);
        break;
    default:
        match = func_ov020_021c63d4(player, slot, Card_GetAttribute(card));
        break;
    }
    return match ? 0x800 : 0;
}
