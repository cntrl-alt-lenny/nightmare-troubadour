#include "../game/ov020_duel.h"
#include "../game/ov020_turn_view.h"

extern void func_ov020_021c80dc(int player, int slot, int bit, int enabled);
extern u32 Card_GetType(int id);
extern int Ov020_CountActiveCards(int id);
extern void func_ov020_021bb6c0(int player, int slot, int kindAndParameter, int pair, int value);

void func_ov020_021bc2d4(int player, int slot, Ov020CardWord *card, int active) {
    Ov020Slot *entry = Ov020_GetSlot(player, slot);
    u16 id = card->id;

    Ov020_ClearDuelBytes(entry, sizeof(Ov020Slot));
    Ov020_CopyCardWord(&entry->card, card);
    entry->serial = data_ov020_0227fc6c.serial++;
    entry->battlePosition = 0;
    entry->faceUp = active;
    data_ov020_0227fc14[card->player + card->index * 2].count++;
    entry->counter = 0;
    func_ov020_021c80dc(player, slot, 0, player != card->player);
    func_ov020_021c80dc(player, slot, 0x13, active == 0);
    if (active != 0) {
        return;
    }
    if (Card_GetType(id) != 0x16) {
        return;
    }
    if (Ov020_CountActiveCards(0x1390) == 0) {
        return;
    }
    func_ov020_021bb6c0(player, slot, ((u8)(player == data_ov020_0227fc6c.turnPlayer) << 4) | 1, 0x1390, 0);
}
