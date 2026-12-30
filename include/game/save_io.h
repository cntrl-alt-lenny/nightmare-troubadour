#ifndef GAME_SAVE_IO_H_
#define GAME_SAVE_IO_H_

#include "game/named_deck.h"
#include "game/types.h"

/* The sequence number increases once per save. Two consecutive slots get the same data. */
typedef struct {
    u32 unk00, unk04, unk08, unk0c;
} SaveBlock;

extern int CARD_IsEnabled(void);
extern void Cartridge_LockBackup(int lock_id); /* acquire the card before a transfer */
extern void Cartridge_UnlockBackup(int lock_id); /* release it afterwards */

#define RECIPE_MAGIC 0x59475243
#define RECIPE_ADDRESS(slot) (0x10000 + (slot) * 0x200)

extern int Save_EraseRecipe(int slot);
extern int func_02007944(int slot, const NamedDeck *recipe);

#endif /* GAME_SAVE_IO_H_ */
