#include "../game/ov020_duel.h"
#include "../game/ov020_turn_view.h"

extern void func_ov020_021c80dc(int player, int slot, int bit, int enabled);

void func_ov020_021bc454(int player, int slot, Ov020CardWord *card, int value, int active) {
    Ov020Slot *entry = Ov020_GetSlot(player, slot);

    Ov020_ClearDuelBytes(entry, sizeof(Ov020Slot));
    Ov020_CopyCardWord(&entry->card, card);
    entry->serial = data_ov020_0227fc6c.serial++;
    entry->battlePosition = value;
    entry->faceUp = active;
    data_ov020_0227fc14[card->player + card->index * 2].count++;
    Ov020_GetSlot(player, slot)->flags |= 0x100000;
    func_ov020_021c80dc(player, slot, 0, player != card->player);
}
