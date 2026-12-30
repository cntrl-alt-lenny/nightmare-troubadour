/* game/ov000_core.h: overlay 0, the story base: event scripts, portraits, menus.
 *
 * The scenes that run on top of it (the player's room, Duel Academy, the map) call these
 * functions. Overlays 11 (the map) and 12 (the player's room) use this header; ov013_core.h has
 * its own copy of most of it. */
#ifndef GAME_OV000_CORE_H_
#define GAME_OV000_CORE_H_

#include "game/text.h"
#include "ov000_curve.h"
#include "scene2d.h"

/* The two screens: 0 is the main engine and 1 the sub engine. These functions only note what is
 * wanted; Ov000_UpdateScreens writes it to the registers. Planes are PLANE_... bits. */
#define PLANE_BACKDROP 32
#define PLANES_AND_BACKDROP 63
extern void Ov000_ShowPlanes(int screen, int planes);
extern void Ov000_HidePlanes(int screen, int planes);
/* The brightness of some planes, -16 (black) to 16 (white). With all planes it is that of the whole
 * screen, and the blending below goes on. */
extern void Ov000_AddBrightPlanes(int screen, int planes);
extern void Ov000_SetBrightness(int screen, int brightness);
/* Blends the planes `first` with those of `second` that are behind them; weights are 0 to 16. */
extern void Ov000_FadeIn(int white, int frames);    /* from black or white, both screens */
extern void Ov000_FadeOut(int white, int frames);
extern int Ov000_IsFadeOver(void);
extern void Ov000_UpdateScreens(void);

/* The camera of a 3D view. The functions work on the one that was chosen last. */
#include <nitro/vec.h>
typedef struct {
    Vec3 position, target, up;
    char pad24[0x30];
} CameraView;                       /* 0x54 bytes */

/* What the camera follows from. */
enum {
    CAMERA_AROUND_TARGET,           /* the position follows from target, angles and distance */
    CAMERA_FROM_POSITION,           /* the target follows from position, angles and distance */
    CAMERA_FROM_POSITION_2,
    CAMERA_BY_CALLBACK,             /* the same, and a callback moves it */
    CAMERA_FREE                     /* position and target are set; a callback moves it */
};

/* Called once a frame while the camera moves; timer counts the move down. */
typedef int (*CameraCallback)(u16 *timer);
typedef struct Camera {
    int fovySin, fovyCos;           /* of the field of view */
    int aspect, nearClip, farClip;
    int unk14, unk18, unk1c, unk20; /* a guess: the edges of the screen in pixels */
    CameraView view;                /* 0x24 */
    CameraView viewStart;           /* 0x78: a move goes from here */
    CameraView viewDelta;           /* 0xcc: this far */
    int distance, distanceStart, distanceDelta;     /* 0x120: from position to target */
    short angleX, angleY, angleZ;   /* 0x12c: 0x10000 is a turn */
    short angleXStart, angleYStart, angleZStart;
    short angleXDelta, angleYDelta, angleZDelta;
    u16 timer;                      /* 0x13e: 256 to 0; 0: no move */
    union {
        struct {
            int mode : 4;           /* CAMERA_... */
            u32 unk140_4 : 2;       /* the first argument of Ov000_InitCamera */
            u32 unk140_6 : 3;
            u32 unk140_9 : 1;       /* the second one */
        };
        u32 flags;                  /* the scenes set 0x40 in every frame */
    };
    CameraCallback callback;        /* 0x144 */
} Camera;                           /* 0x148 bytes */

/* A path through points, as smooth curves between them. Overlay 12 moves the camera on one, and
 * overlay 11 the player. */
typedef struct {
    Vec3 position;
    Vec3 tangent;                   /* how fast and where to it goes here */
    int duration;                   /* to the next point */
} PathPoint;                        /* 0x1c bytes */
typedef struct {
    PathPoint *points;
    int duration;                   /* of all */
    int count, capacity;
    u32 hasTangents : 1;
} CurvePath;
enum { PATH_PLAIN, PATH_SMOOTH, PATH_SMOOTH_SCALED };       /* for Ov000_FinishPath */

/* A button on the touch screen, a rectangle or, with height 0, a circle. */
enum { BUTTON_IDLE, BUTTON_PRESSED };       /* state */
typedef struct Ov000Button {
    u32 active : 1;                 /* takes input */
    u32 shown : 1;
    u32 chosen : 1;                 /* the pen was lifted from it */
    u32 state : 4;
    u32 x : 9, y : 9, : 7;
    u32 width : 8, height : 8;
    u32 animation : 8;
    s32 frame : 8;                  /* -1: the animation runs */
    u32 id : 8, : 8;                /* 0x08 */
    u32 held : 1;                   /* the pen came down on it */
    u32 penOn : 1;                  /* and has not left it since */
    u32 cleared : 1;                /* the choice was taken back */
    u32 : 13;
    int unk0c;
    int (*draw)(struct Ov000Button *button);
} Ov000Button;                      /* 0x14 bytes */
extern void Ov000_DrawButton(Ov000Button *button);

/* Opens a menu with 2 + size choices, in one text with line breaks. */
/* `back`: 1 has a button to go back, with 0 the player has to choose. */
enum {
    MENU_PHASE_NONE, MENU_PHASE_STARTS, MENU_PHASE_LOADS, MENU_PHASE_OPENS, MENU_PHASE_READY,
    MENU_PHASE_CHOSEN, MENU_PHASE_CLOSES, MENU_PHASE_CLOSED, MENU_PHASE_DONE
};

/* Where the lines of the menus are, by size. */
#define MENU_LINES 4
typedef struct {
    short x, y, width, height;
} MenuLine;
typedef struct {
    MenuLine heading;
    MenuLine choices[MENU_LINES];
} MenuLayout;

/* Scripts */
enum { STORY_PLACE_MAP, STORY_PLACE_ROOM, STORY_PLACE_ACADEMY };

/* Of main: what the story does next */
struct StoryRequest;
/* What a script talks about, at 0x810 of the work of the game system */
typedef StoryRequest ScriptWork;                       /* 0x20 bytes */
/* A duel follows: a guess, because the map sets duelist and place with these two. */
#define SCRIPT_FLAG_100 0x100
#define SCRIPT_FLAG_200 0x200
#define TRIGGER_ACADEMY 3
/* Text_LoadFonts  loads fonts, one bit for each */

/* The main 3D engine */
#define REG_DISP3DCNT (*(volatile u16 *)0x04000060)
#define REG_SWAP_BUFFERS (*(volatile u32 *)0x04000540)
#define REG_VIEWPORT (*(volatile u32 *)0x04000580)

#endif /* GAME_OV000_CORE_H_ */
