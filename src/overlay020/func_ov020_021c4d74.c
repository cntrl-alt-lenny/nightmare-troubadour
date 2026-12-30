typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0_0 : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
} Unk_Card;

extern void func_ov020_021bfb0c(int player, Unk_Card *card);
extern void func_ov020_021bfb60(int player, Unk_Card *card);
extern void func_ov020_021bfbb4(int player, Unk_Card *card);
extern void func_ov020_021c5c10(Unk_Card *card);
extern void func_ov020_021c5b60(Unk_Card *card, int value);
extern void func_ov020_021c6320(int player, Unk_Card *card);
extern void func_ov020_021be508(int player, int slot, Unk_Card *card, int value, int active);
extern void func_ov020_021be388(int player, int slot, Unk_Card *card, int active);
extern void func_ov020_021bd4e8(Unk_Card *card);

void func_ov020_021c4d74(int player, int area, int value, Unk_Card *card) {
    switch (area) {
    case 12:
        func_ov020_021bfb0c(player, card);
        break;
    case 13:
        if (value != 0) {
            func_ov020_021bfb60(player, card);
        } else {
            func_ov020_021bfbb4(player, card);
        }
        break;
    case 14:
        func_ov020_021c5c10(card);
        break;
    case 15:
        func_ov020_021c5b60(card, value);
        break;
    case 11:
        func_ov020_021c6320(player, card);
        break;
    default:
        if (area < 5) {
            func_ov020_021be508(player, area, card, ((u16)value >> 8) & 0xff, value & 0xff);
        } else {
            func_ov020_021be388(player, area, card, value & 0xff);
        }
        break;
    }
    if (card->unk0_13 != player) {
        return;
    }
    if (area == 14) {
        return;
    }
    if (area <= 10) {
        return;
    }
    func_ov020_021bd4e8(card);
}
