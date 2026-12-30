#ifndef GAME_SHARED_WORK_H_
#define GAME_SHARED_WORK_H_

#include "game/console_settings.h"

typedef struct {
    char unk00[0x388];
    unsigned int ready[2];     /* 0x388: callback tags of each processor */
    char unk390[0x20];
} SharedWork;

#endif /* GAME_SHARED_WORK_H_ */
