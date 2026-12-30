#include "game/ov020_card_word.h"

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Unk_Card;

typedef union {
    struct {
        u32 copy : 8;
        u32 player : 1;
        u32 unk0_9 : 1;
        u32 unk0_10 : 22;
    } bits;
    u32 raw;
} UnkEvent;

extern void func_ov020_021d4d9c(int player, Ov020CardWord *card, int a);
extern int Ov020_CountActiveCards(int id);
extern void func_ov020_0222a978(int player, int amount);
extern void func_ov020_0222a444(int player);
extern u32 Card_GetType(int id);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern void func_ov020_02220e5c(int event, u32 details);

void func_ov020_021d52a4(int player, int handIndex, Ov020CardWord *record, int opposing) {
    Unk_Card *card = (Unk_Card *)record;
    UnkEvent event;

    if (handIndex < 0) {
        return;
    }
    func_ov020_021d4d9c(player, (Ov020CardWord *)card, opposing ? 1 : 0);
    if (player == card->player && Ov020_CountActiveCards(0x1332) == 0) {
        func_ov020_0222a978(player, 1);
    }
    func_ov020_0222a444(player);
    if (Card_GetType(card->id) == 1) {
        Ov020_QueueAddPlayerEffect(player, 0x14e2, 2, 0);
    }
    event.bits.player = player;
    event.bits.unk0_9 = 1;
    event.bits.copy = card->player + (card->index << 1);
    func_ov020_02220e5c(0x1d, event.raw);
}
