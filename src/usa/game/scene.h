#ifndef GAME_SCENE_H_
#define GAME_SCENE_H_

#include "../game/shared_scene.h"

/* Scene_RequestByMode requests overlays if needed and returns the callback. */
typedef struct {
    SceneStep callback;
    int overlay, secondOverlay;     /* overlay -1: nothing to load */
    const char *unk0c;
} SceneEntry;

extern SceneEntry gSceneTable[];

/* A mode selects a scene index, -1 for none, or a callback with a nonzero top byte. */
typedef union {
    int index;
    SceneStep callback;
} SceneModeTarget;

extern volatile SceneModeTarget gSceneModeTargets[69];

extern SceneStep Scene_RequestByMode(int mode);
extern int Scene_GetMode(void);
extern void Scene_SetFunction(SceneStep scene);
extern void Scene_Push(void);

extern void Main_SetTransferPoll(int (*poll)(void));
extern void func_02006b98(int first, int second, SceneStep start);
extern void Scene_RecordCurrent(void);
extern void VBlank_SetSoundCallback(void (*callback)(void));

#endif /* GAME_SCENE_H_ */
