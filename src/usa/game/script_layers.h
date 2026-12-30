#ifndef GAME_SCRIPT_LAYERS_H_
#define GAME_SCRIPT_LAYERS_H_

#include "../game/script_player.h"
#include "../game/script_objects.h"

extern int Script_ComputeDampedShake(int elapsed, int duration, int unused, int *target, int *out);
extern int Script_DrawAll(ScriptPlayer *player);
extern int Script_SendSpriteLists(void);
extern int Script_UpdateAll(ScriptPlayer *player);
extern int Script_UpdateWindowPlanes(ScriptEffect *effect);

#endif /* GAME_SCRIPT_LAYERS_H_ */
