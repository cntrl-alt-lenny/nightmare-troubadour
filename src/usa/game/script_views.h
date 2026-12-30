#ifndef GAME_SCRIPT_VIEWS_H_
#define GAME_SCRIPT_VIEWS_H_

#include "../game/script_player.h"
#include "../game/script_state.h"
#include "game/types.h"
#include "../game/script_objects.h"

extern int ScriptObject_Compare(ScriptObjectState *object, u32 flags, int index, int right);
extern int ScriptPlayer_GetOption(int option);
extern int ScriptPlayer_PauseUpdates(Script *slot);
extern int Script_ApplyEffect(ScriptEffect *effect);
extern int Script_FreeCameraMotions(ScriptCamera *o);
extern int Script_FreeEffectMotions(ScriptEffect *o);
extern int Script_GetCameraVectors(ScriptCamera *src, ScriptVec *o1, ScriptVec *o2, ScriptVec *o3);
extern int Script_ResetLights(ScriptLightSet *o);

#endif /* GAME_SCRIPT_VIEWS_H_ */
