#ifndef GAME_SAVE_IO_H_
#define GAME_SAVE_IO_H_

#include "game/named_deck.h"

extern int CARD_IsEnabled(void);
extern void Cartridge_LockBackup(int lock_id); /* acquire the card before a transfer */
extern void Cartridge_UnlockBackup(int lock_id); /* release it afterwards */

extern int Save_EraseRecipe(int slot);
extern int func_02007944(int slot, const NamedDeck *recipe);

#endif /* GAME_SAVE_IO_H_ */
