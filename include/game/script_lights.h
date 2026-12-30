#ifndef GAME_SCRIPT_LIGHTS_H_
#define GAME_SCRIPT_LIGHTS_H_

#include "game/types.h"
#include "script_objects.h"

typedef struct { u16 rgb555[4]; } LightColours;
typedef struct { ScriptLightDirection vectors[4]; } LightDirections;

extern const LightColours gScriptLightColours;
extern const LightDirections gDefaultLightDirections;

#endif
