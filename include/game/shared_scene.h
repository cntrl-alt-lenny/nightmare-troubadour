#ifndef GAME_SHARED_SCENE_H_
#define GAME_SHARED_SCENE_H_

#include "game/types.h"

/* A step of a scene runs once a frame and returns 1 when it is finished. */
typedef int (*SceneStep)(void);

typedef struct {
    SceneStep scene;
    void (*vblank)(void);
    void (*wirelessCallback)(void);
    void (*soundCallback)(void);
    int (*poll)(void);
    char unk14[0xb40];
    int step;                       /* 0xb54: of the scene that runs */
    int part;      /* part of a step, or the duel selection row */
    int unkb5c;
    int unkb60;
    int music, lastMusic;           /* 0xb64 */
    u32 fieldBackground;
    char unkb70[0x28c];
    struct { int unkdfc, unke00; };
} SharedState;                      /* 0xe04 bytes */
extern SharedState gSharedState;

#endif /* GAME_SHARED_SCENE_H_ */
