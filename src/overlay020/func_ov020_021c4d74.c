#include "game/ov020_shared.h"

extern void func_ov020_021bfb0c(int player, Ov020_021bd4e8 *card);
extern void func_ov020_021bfb60(int player, Ov020_021bd4e8 *card);
extern void func_ov020_021bfbb4(int player, Ov020_021bd4e8 *card);
extern void func_ov020_021c5c10(Ov020_021bd4e8 *card);
extern void func_ov020_021c5b60(Ov020_021bd4e8 *card, int value);
extern void func_ov020_021c6320(int player, Ov020_021bd4e8 *card);
extern void func_ov020_021be508(int player, int slot, Ov020_021bd4e8 *card, int value, int active);
extern void func_ov020_021be388(int player, int slot, Ov020_021bd4e8 *card, int active);
extern void func_ov020_021bd4e8(Ov020_021bd4e8 *card);

void func_ov020_021c4d74(int player, int area, int value, Ov020_021bd4e8 *card) {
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
    if (card->player != player) {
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
