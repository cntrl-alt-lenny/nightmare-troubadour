#ifndef GAME_SPRITE_LIST_H_
#define GAME_SPRITE_LIST_H_

#include "../game/sprite_cell.h"
#include "game/types.h"

/* The game links sprites in reverse insertion order within each of 32 groups. Sending
 * the list copies six bytes per sprite, leaving the affine matrix words in place. */
enum { SPRITES_PER_ENGINE = 128, SPRITE_ORDERS = 32, SPRITE_END = -1 };
typedef struct {
    Sprite sprite;
    short next;
    short unk0a;
} SpriteEntry;
typedef struct {
    Sprite output[SPRITES_PER_ENGINE];
    SpriteEntry entries[SPRITES_PER_ENGINE];
    u16 count;                      /* 0xa00 */
    short first[SPRITE_ORDERS];
    u16 unka42;
    int engine;
    void (*send)(const void *sprites, unsigned int offset, u32 size);
} SpriteQueue;                      /* 0xa4c bytes */

extern Sprite *SpriteList_GetAffine(int engine, int index);
extern void SpriteList_MakeMatrix(int scaleX, int scaleY, int angle, int *matrix);

extern SpriteQueue *data_02092564, *data_02092568;

#endif /* GAME_SPRITE_LIST_H_ */
