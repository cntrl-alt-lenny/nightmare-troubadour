#include "game/ov020_player.h"

typedef struct Ov020Node {
    u16 unk0;
    u16 unk2_0 : 4;
    u16 unk2_4 : 4;
    u16 unk2_8 : 8;
    u16 unk4;
    u16 unk6;
} Ov020Node;

typedef union {
    u32 raw;
    struct {
        u32 unk0_0 : 8;
        u32 unk0_8 : 1;
        u32 unk0_9 : 23;
    } bits;
} UnkEvent;

extern int func_ov020_021e04ec(u32 packed, int copy, int value);

int func_ov020_021da624(Ov020Node *node, UnkEvent *event) {
    if (node->unk2_0 == 10) {
        int player = node->unk0 & 0xff;
        int slot = (node->unk0 >> 8) & 0xff;

        if (player != event->bits.unk0_8) {
            if (Ov020_GetSlot(player, slot)->card.id == 0x18d1) {
                func_ov020_021e04ec((((unsigned int)player << 31) & 0x80000000) | 0x2c4e18d1,
                                    (u16)(Ov020_GetSlot(player, slot)->card.index * 2 +
                                          Ov020_GetSlot(player, slot)->card.player),
                                    event->raw);
            }
        }
    }
    return 0;
}
