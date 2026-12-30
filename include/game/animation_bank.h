#ifndef GAME_ANIMATION_BANK_H_
#define GAME_ANIMATION_BANK_H_

#include "game/animation_data.h"

/* GetUnpackedAnimBankImpl_ returns the same block after UnpackNAN fixes its offsets. */
typedef struct AnimationBank {
    unsigned short count, unk02;
    G2dAnimSequence *sequences;
    char unk08[0x10];
} AnimationBank;

#endif /* GAME_ANIMATION_BANK_H_ */
