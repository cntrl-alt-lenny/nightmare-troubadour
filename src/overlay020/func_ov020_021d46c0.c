#include "game/ov020_duel.h"
#include "game/ov020_player_fields.h"

typedef union {
    struct {
        u32 copy : 8;
        u32 player : 1;
        u32 unk0_9 : 1;
        u32 unk0_10 : 22;
    } bits;
    u32 raw;
} UnkEvent;

extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov020_QueueShowHandCard(int player, int copy);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);
extern void func_ov020_02220e5c(int event, u32 details);

int func_ov020_021d46c0(int player, Ov020CardWord *card) {
    UnkEvent event;
    int copy = card->player + (card->index << 1);
    u32 count = gOv020_Duel_DeckCount[player & 1].value;
    u32 i;

    for (i = 0; i < count; i++) {
        if (copy == gOv020_Duel.players[player & 1].deck[i].player +
                (gOv020_Duel.players[player & 1].deck[i].index << 1)) {
            u32 handCount = gOv020_HandCounts[player & 1].value;

            event.bits.player = player;
            event.bits.unk0_9 = 1;
            event.bits.copy = copy;
            Ov020_QueueCommand(0x3e, (u16)(((copy & 0xff) << 6) | ((player & 1) | 0x1a)),
                    (u16)(((handCount & 0xff) << 6) | ((player & 1) | 0x16)), 0);
            Ov020_QueueShowHandCard(player, copy);
            if (card->id == 0x17cc) {
                func_ov020_021e04ec((((unsigned int)player << 31) & 0x80000000) | 0x34500000 | (card->id & 0xffff),
                        (u16)copy, event.raw);
            }
            func_ov020_02220e5c(0x1a, event.raw);
            return 1;
        }
        count = gOv020_Duel.players[player & 1].deckCount;
    }
    return 0;
}
