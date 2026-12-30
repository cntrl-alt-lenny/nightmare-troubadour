#ifndef GAME_PUZZLE_PATH_H_
#define GAME_PUZZLE_PATH_H_

#include "game/types.h"

typedef struct {
    const char *puzzlePath;
    u32 saveSequence;  /* Independently updated by Save_Read and Save_Write. */
} PuzzlePathAndSequence;

#endif
