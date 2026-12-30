#include "../game/ov020_queue_moves.h"
#include "../game/ov020_shared.h"

extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void Ov020_QueueRemoveFromPlayByHandCopy(int player, Ov020CardWord *card, int flags) {
    int playerBit = (player != 0) ? 0x8000 : 0;

    Ov020_QueueCommand((u16)(playerBit | 0x32),
            (u16)(((u8)(card->index * 2 + card->player) << 8) | 0xb), (u16)flags, 0);
}
