/* game/script_objects.h: what a script of the script player drives: camera, models, backgrounds,
 * sprites and screen effects. */
#ifndef GAME_SCRIPT_OBJECTS_H_
#define GAME_SCRIPT_OBJECTS_H_

#include "game/animation_bank.h"
#include "../game/background_load.h"
#include "../game/script_player.h"
#include "game/types.h"
#include "scene2d.h"
#include "script_state.h"
#include "object3d.h"

/* A command word: the number in the top byte, then how to read the operands, then the first one. */
#define COMMAND(word) ((word) >> 24)

typedef Vec3 ScriptVec;

/* A value moving to a target over some frames. */
typedef struct ScriptMotion {
    ScriptVec from;                 /* the value when the move was set up */
    short slot;                     /* in gScriptShared.items, -1: none */
    signed char kind;               /* MOTION_*: the function that gives the values between */
    union {
        u8 flags;                   /* the byte of active, where its address is kept */
        u8 active : 1;
    };
} ScriptMotion;                     /* 0x10 bytes */

enum { SCRIPT_CAMERA_MOTIONS = 3 };
enum { MOTION_TO_TARGET, MOTION_SHAKE };      /* a shake dies down to zero */

typedef struct ScriptCamera {
    ScriptObjectState state;
    ScriptVec eye, target, up;      /* 0x68 */
    ScriptVec shake;                /* 0x8c */
    union {
        ScriptMotion motions[SCRIPT_CAMERA_MOTIONS];        /* 0x98 */
        struct {
            ScriptMotion eyeMotion, targetMotion, shakeMotion;
        };
    };
    short priority;                 /* 0xc8: of BG0, which shows the 3D picture */
    short clearAlpha;               /* 0xca */
    u16 clearColour;                /* 0xcc */
    u16 active : 1, visible : 1;    /* 0xce */
} ScriptCamera;                     /* 0xd0 bytes */

/* The four lights of the 3D engine. */
typedef struct { short x, y, z; } ScriptLightDirection;

typedef struct {
    union {
        ScriptLightDirection direction;
        struct { short x, y, z; };
    };
    u16 colour;
} ScriptLight;

typedef struct ScriptLightSet {
    ScriptObjectState state;
    ScriptLight lights[4];                    /* 0x68 */
} ScriptLightSet;                   /* 0x88 bytes */

/* A model made of triangles or quads of its own, as it stands in the script data. */
typedef struct {
    short unk00;
    short count;                    /* of triangles or quads */
    void *unk4, *unk8;
    char *texture;
    char format;
    u8 widthIndex, heightIndex, unk13;
    int textureAddress, paletteAddress;
    ScriptVec pos;                  /* 0x1c */
    int flags;                      /* MESH_KEEP_* */
} ScriptMeshData;                   /* 0x2c bytes */

/* A model from the files of an archive, as it stands in the script data. */
typedef struct {
    const char *archive;
    const char *unk4, *unk8, *unkc, *unk10, *unk14;
    ScriptVec pos;                  /* 0x18 */
    int flags;
} ScriptModelData;                  /* 0x28 bytes */

enum { SCRIPT_MODEL_MOTIONS = 6, SCRIPT_MODEL_ANIMATION_FILES = 7 };

typedef struct {
    void *file;
    void *animationFiles[SCRIPT_MODEL_ANIMATION_FILES];
    Object3d *object;               /* 0x20 */
    short source;
    u16 borrowed : 1;
} ScriptModelResources;             /* 0x28 bytes */

struct NarcHeader;

typedef struct ScriptModel {
    ScriptObjectState state;
    union {
        ScriptMeshData mesh;        /* 0x68 */
        struct {
            ScriptModelData data;
            ScriptModelResources resources; /* 0x90 */
        };
    };
    ScriptVec pos, rot, scale;      /* 0xb8 */
    ScriptVec alpha, shake, brightness;
    ScriptMotion motions[SCRIPT_MODEL_MOTIONS]; /* 0x100 */
    u32 drawnFrame;                 /* 0x160 */
    short paletteBrightness;
    union {
        u16 flags;
        struct {
            u16 active : 1, visible : 1, isMesh : 1, billboard : 1;
            u16 unscaled : 1, whiteDiffuse : 1, unk166_6 : 1, loading : 1;
            u16 lightMask : 4, : 4;
        };
    };
} ScriptModel;                      /* 0x168 bytes */

typedef struct {
    ScriptModel models[0x80];
    ModelTexture texture;
} ScriptModels;
extern ScriptModels data_0218f1d4;

/* A background in the script data. */
typedef struct {
    const char *file;
    char unk04[0x4];
    int tileOffset, paletteOffset;  /* 0x08 */
    ScriptVec unk10;
    u32 flags;                      /* 1: extended palette, 2: tiles past the first 16 KB block,
                                     * 4: no tiles, 8: no palette */
} ScriptBackgroundData;             /* 0x20 bytes */

typedef struct ScriptBackground {
    ScriptObjectState state;
    ScriptBackgroundData data;      /* 0x68 */
    GraphicsLoadRequest load;       /* 0x88 */
    ScriptVec pos;                  /* 0xac */
    ScriptMotion motion;            /* 0xb8 */
    short layer, priority;
    short unkcc;
    u16 active : 1, visible : 1, unkce_2 : 1, loading : 1;
} ScriptBackground;                 /* 0xd0 bytes */

/* A sprite of one picture, in the script data. */
typedef struct {
    const char *file;
    u8 colourMode, size;            /* size: the number of a shape and size */
    u16 unk06;
    u32 pictureOffset, paletteOffset;       /* 0x08: in video memory */
    ScriptVec pos;                  /* 0x10 */
    u32 flags;
} ScriptSpriteData;                 /* 0x20 bytes */

/* A sprite with cell animations, in the script data. */
typedef struct {
    const char *picture, *palette, *cells, *animations;
    u8 colourMode;                  /* 0x10 */
    u8 animationCount;              /* 0x11: how many of ScriptCellSet.cellAnimations are used */
    u8 unk12[2];
    int pictureOffset, paletteOffset;       /* 0x14 */
    ScriptVec pos;                  /* 0x1c */
    u32 flags;                      /* 1: extended palette, 2: load neither pictures nor palette */
} ScriptAnimationData;              /* 0x2c bytes */

enum { SCRIPT_SPRITE_CELLS = 32 };

/* The loaded cell animations of a sprite. */
typedef struct {
    AnimationBank *animations;
    CellBank *cells;
    CellAnimation *cellAnimations[SCRIPT_SPRITE_CELLS];     /* 0x08 */
    void *loaded[2];                /* 0x88: the files */
    u16 paused[SCRIPT_SPRITE_CELLS];
    u16 playbackFlags[SCRIPT_SPRITE_CELLS];  /* bit 0 restarts the animation */
    u32 mask;                       /* 0x110: bit n: animation n is drawn */
} ScriptCellSet;                    /* 0x114 bytes */

typedef struct ScriptSprite {
    ScriptObjectState state;
    union {
        struct {
            ScriptSpriteData data;                  /* 0x68 */
            GraphicsLoadRequest load;               /* 0x88 */
        } still;
        struct {
            ScriptAnimationData data;               /* 0x68 */
            ScriptCellSet set;                      /* 0x94 */
        } animated;
    };
    ScriptVec pos;                  /* 0x1a8: x and y in 16ths of a pixel */
    ScriptMotion motion;            /* 0x1b4 */
    short screen;                   /* 0x1c4 */
    short priority;
    short order;
    u16 active : 1, visible : 1, isStill : 1, loading : 1;
} ScriptSprite;                     /* 0x1cc bytes */

enum { SCRIPT_EFFECT_NONE, SCRIPT_EFFECT_BRIGHTNESS, SCRIPT_EFFECT_WINDOW, SCRIPT_EFFECT_BLEND };

typedef struct ScriptEffect {
    ScriptObjectState state;
    ScriptVec brightness;
    ScriptVec windowStart, windowEnd;       /* 0x74 */
    ScriptVec blend;                /* 0x8c: coefficients and brightness */
    union {                          /* 0x98 */
        ScriptMotion motions[4];
        struct {
            ScriptMotion brightnessMotion, windowStartMotion, windowEndMotion, blendMotion;
        };
    };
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

ScriptObjectState *func_0202072c(const void *commands);
ScriptCamera *func_020212c4(const void *commands);
ScriptLightSet *func_020218c0(const void *commands);
ScriptModel *func_02023b50(const void *commands);
ScriptBackground *func_02024a08(const void *commands);
ScriptEffect *func_02026804(const void *commands);
extern ScriptSprite data_0219ac74[128];
ScriptSprite *func_02025aa8(const void *commands);

#endif /* GAME_SCRIPT_OBJECTS_H_ */
