#ifndef GAME_SPRITE_LIST_H_
#define GAME_SPRITE_LIST_H_

#include "game/sprite_cell.h"

extern Sprite *SpriteList_GetAffine(int engine, int index);
extern void SpriteList_MakeMatrix(int scaleX, int scaleY, int angle, int *matrix);

#endif /* GAME_SPRITE_LIST_H_ */
