#include "../game/ov020_card_word.h"

extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void func_ov020_021d27b8(int player, Ov020CardWord *card, int opposing) {
    int flags = (opposing != 0) ? 1 : 0;
    int playerBit = (player != 0) ? 0x8000 : 0;

    Ov020_QueueCommand((u16)(playerBit | 0x32),
            (u16)(((u8)(card->index * 2 + card->player) << 8) | 0xe), (u16)flags, 0);
}
