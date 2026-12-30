/* game/script_objects.h: what a script of the script player drives: camera, models, backgrounds,
 * sprites and screen effects. */
#ifndef GAME_SCRIPT_OBJECTS_H_
#define GAME_SCRIPT_OBJECTS_H_

#include "game/script_player.h"
#include "game/types.h"
#include "script_state.h"

/* A command word: the number in the top byte, then how to read the operands, then the first one. */
#define COMMAND(word) ((word) >> 24)

typedef struct ScriptVec {
    int x, y, z;
} ScriptVec;

/* A value moving to a target over some frames. */
typedef struct ScriptMotion {
    ScriptVec unk00;
    short slot;                     /* in gScriptShared.items, -1: none */
    signed char unk0e;
    union {
        u8 flags;                   /* the byte of active, where its address is kept */
        u8 active : 1;
    };
} ScriptMotion;                     /* 0x10 bytes */

enum { SCRIPT_CAMERA_MOTIONS = 3 };

typedef struct ScriptCamera {
    ScriptObjectState state;
    ScriptVec eye, target, up;      /* 0x68 */
    ScriptVec unk8c;
    ScriptMotion motions[SCRIPT_CAMERA_MOTIONS];
    short priority;                 /* 0xc8: of BG0, which shows the 3D picture */
    short clearAlpha;               /* 0xca */
    u16 clearColour;                /* 0xcc */
    u16 active : 1, visible : 1;    /* 0xce */
} ScriptCamera;                     /* 0xd0 bytes */

/* The four lights of the 3D engine. */
typedef struct { short x, unk02, unk04; } ScriptLightDirection;

typedef struct {
    union {
        ScriptLightDirection direction;
        struct { short x, unk02, unk04; };
    };
    u16 colour;
} ScriptLight;

typedef struct ScriptLightSet {
    ScriptObjectState unk00;
    ScriptLight lights[4];                    /* 0x68 */
} ScriptLightSet;                   /* 0x88 bytes */

/* Room for a mounted archive image, MountedArchive of game/file_system.h: that header cannot be
 * included beside a u32 of one's own. */
typedef struct MountedArchive {
    char unk00[0x68];
} MountedArchive;
struct NarcHeader;

enum { SCRIPT_EFFECT_NONE, SCRIPT_EFFECT_BRIGHTNESS, SCRIPT_EFFECT_WINDOW, SCRIPT_EFFECT_BLEND };

typedef struct ScriptEffect {
    ScriptObjectState state;
    ScriptVec brightness;
    ScriptVec windowStart, windowEnd;       /* 0x74 */
    ScriptVec blend;                /* 0x8c: coefficients and brightness */
    ScriptMotion motions[4];
    int mode;                       /* 0xd8: SCRIPT_EFFECT_* */
    short window;
    u16 windowInside, windowOutside;        /* 0xde: plane masks */
    short engine;                   /* 0xe2 */
    u16 blendFirst, blendSecond;    /* 0xe4: plane masks */
    short blendType;                /* 0xe8: 0: alpha, 1: alpha and brightness */
    u16 active : 1, visible : 1;    /* 0xea */
} ScriptEffect;                     /* 0xec bytes */

extern Script *Script_GetCurrent(void);
/* A null slot selects the current script. */
extern int Script_FreeMotionSlot(int slot);

extern int Script_SetCameraLayerPriority(ScriptCamera *camera);
extern int Script_UpdateCameraPlanes(ScriptCamera *camera);
extern int Script_SetClearColour(ScriptCamera *camera);

extern int Script_EnableWindowEffect(ScriptEffect *effect);
extern int Script_DisableWindowEffect(ScriptEffect *effect);
extern int Script_SetWindowMasks(ScriptEffect *effect);

#endif /* GAME_SCRIPT_OBJECTS_H_ */
