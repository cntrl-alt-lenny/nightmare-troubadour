#include "game/ov020_card_word.h"

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} UnkCard;

extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void func_ov020_021d4874(int player, Ov020CardWord *record, int opposing) {
    UnkCard *card = (UnkCard *)record;
    int flags = (opposing != 0) ? 1 : 0;
    int playerBit = (player != 0) ? 0x8000 : 0;

    Ov020_QueueCommand((u16)(playerBit | 0x32),
            (u16)(((u8)(card->index * 2 + card->player) << 8) | 0xe), (u16)flags, 0);
}
