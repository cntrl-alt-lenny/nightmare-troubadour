#include "../game/ov020_card_word.h"

extern void func_ov020_021c3b54(const Ov020CardWord *card);
extern void func_ov020_021bc454(int player, int slot, Ov020CardWord *card, int value, int active);
extern void func_ov020_021bc2d4(int player, int slot, Ov020CardWord *card, int active);
extern void func_ov020_021bb434(Ov020CardWord *card);

void func_ov020_021c2cb8(int player, int area, int value, Ov020CardWord *card) {
    switch (area) {
    case 12:
        Ov020_AddToExtraDeck(player, card);
        break;
    case 13:
        if (value != 0) {
            Ov020_PutOnBottomOfDeck(player, card);
        } else {
            Ov020_PutOnTopOfDeck(player, card);
        }
        break;
    case 14:
        func_ov020_021c3b54(card);
        break;
    case 15:
        Ov020_AddToRemoved(card, value);
        break;
    case 11:
        Ov020_AddToHand(player, card);
        break;
    default:
        if (area < 5) {
            func_ov020_021bc454(player, area, card, ((u16)value >> 8) & 0xff, value & 0xff);
        } else {
            func_ov020_021bc2d4(player, area, card, value & 0xff);
        }
        break;
    }
    if (card->player != player) {
        return;
    }
    if (area == 14) {
        return;
    }
    if (area <= 10) {
        return;
    }
    func_ov020_021bb434(card);
}
