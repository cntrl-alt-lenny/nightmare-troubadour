#ifndef GAME_SAVE_IO_H_
#define GAME_SAVE_IO_H_

#include "../game/named_deck.h"
#include "game/types.h"

/* The sequence number increases once per save. Two consecutive slots get the same data. */
typedef struct {
    u32 unk00, unk04, unk08, unk0c;
} SaveBlock;

unsigned int func_02008fcc(const void *source, int size);
extern int CARD_IsEnabled(void);
extern void Cartridge_LockBackup(unsigned short lock_id); /* acquire the card before a transfer */
extern void Cartridge_UnlockBackup(unsigned short lock_id); /* release it afterwards */

#define RECIPE_MAGIC 0x59475243
#define RECIPE_ADDRESS(slot) ((slot) * 0x108 + 0xca8)

extern int Save_EraseRecipe(int slot);
extern int func_02007868(int slot, const NamedDeck *recipe);

#endif /* GAME_SAVE_IO_H_ */
