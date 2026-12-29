#ifndef GAME_SCENE_H_
#define GAME_SCENE_H_

#include "scene2d.h"

/* A scene returns non-zero when it finishes. Scene_StartNext increments the mode
 * before looking up the next callback. That is why a return often subtracts one. */
typedef struct {
    SceneStep callback;
} SceneDispatch;

/* Scene_RequestByMode requests overlays if needed and returns the callback. */
typedef struct {
    SceneStep callback;
    int overlay, secondOverlay;     /* overlay -1: nothing to load */
    const char *label;              /* the name of the scene, in Shift_JIS */
} SceneEntry;

extern SceneEntry gSceneTable[];

/* A mode selects a scene index, -1 for none, or a callback with a nonzero top byte. */
typedef union {
    int index;
    SceneStep callback;
} SceneModeTarget;

extern volatile SceneModeTarget gSceneModeTargets[58];

#include "scene_random.h"

extern SceneStep Scene_RequestByMode(int mode);

extern void Main_SetTransferPoll(int value);
extern void Overlay_Request(int first, int second, SceneStep start);
extern void VBlank_SetSoundCallback(void (*callback)(void));

#endif /* GAME_SCENE_H_ */
