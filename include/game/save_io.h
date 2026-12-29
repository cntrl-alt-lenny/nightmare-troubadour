#ifndef GAME_SAVE_IO_H_
#define GAME_SAVE_IO_H_

#include "scene2d.h"
#include "save_labels.h"
#include "puzzle_path.h"

/* The sequence number increases once per save. Two consecutive slots get the same data. */
typedef struct {
    u32 magic, sequence, length, checksum;
} SaveBlock;
enum { SAVE_SLOTS = 8, SAVE_RECIPES = 50 };
#define SAVE_MAGIC 0x59474454
#define SAVE_BYTES sizeof(Save)
#define SAVE_ADDRESS(slot) (0x20000 + (slot) * 0x4000)

/* Save_Read and Save_Write reach the save count through the preceding lastMet word. */
#define SAVE_SEQUENCE SAVE_GLOBALS.file.saveSequence

extern int CARD_IsEnabled(void);
extern void Cartridge_LockBackup(int lock_id); /* acquire the card before a transfer */
extern void Cartridge_UnlockBackup(int lock_id); /* release it afterwards */

#define FRIEND_MAGIC 0x59474652
#define FRIEND_ADDRESS 0x8000
#define FRIEND_BYTES 0x13b0
#define RECIPE_MAGIC 0x59475243
#define RECIPE_ADDRESS(slot) (0x10000 + (slot) * 0x200)

extern int Save_EraseRecipe(int slot);
extern int func_02007944(int slot, const NamedDeck *recipe);

#endif /* GAME_SAVE_IO_H_ */
