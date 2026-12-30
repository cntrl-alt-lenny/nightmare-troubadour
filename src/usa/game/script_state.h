#ifndef GAME_SCRIPT_STATE_H_
#define GAME_SCRIPT_STATE_H_

#include "game/types.h"

enum { PLAYER_STOPPED, PLAYER_RUNNING, PLAYER_DRAW_ONLY };
enum { REQUEST_CLOSE = 1, REQUEST_PAUSE = 2, REQUEST_START = 4, REQUEST_REPLACED = 8 };
enum { OPERAND_NUMBER, OPERAND_VALUE };
enum { SCRIPT_EVENTS = 4, SCRIPT_CALLS = 4, SCRIPT_ITEMS = 256 };

typedef struct ScriptMotionCommand {
    u32 durationAndMode;
    u32 xy;
    u32 z;
} ScriptMotionCommand;

typedef struct ScriptObjectState {
    union {
        u32 *pc;
        ScriptMotionCommand *motionCommand;
        const void *commands;       /* initial address from the script entry */
    };
    int timer;
    short values[32];
    u32 *events[SCRIPT_EVENTS];
    u32 *stack[SCRIPT_CALLS];
} ScriptObjectState;

typedef struct {
    int id;
    union {
        int motionData[3];
        struct ScriptMotionCommand *command;
    };
} ScriptItemState;

enum { LOAD_TEXTURE, LOAD_BACKGROUND, LOAD_SPRITE };    /* ScriptLoadRequest.type */
enum { SCRIPT_LOADS = 0x80 };

#include "script_load_request.h"

typedef struct {
    u32 frame;
    char unk04[0x40];
    ScriptItemState items[SCRIPT_ITEMS];
    ScriptObjectState objects[2];   /* 0x1044 */
    char unk1114[0x200];
    ScriptLoadRequest loads[SCRIPT_LOADS];      /* 0x1314: a ring */
    short unk3114, unk3116;
    char unk3118[0x30];
} ScriptShared;                     /* 0x3148 bytes */
extern ScriptShared gScriptShared;

/* Interior labels used directly by the motion and load routines. */
extern ScriptItemState data_0218bf78[]; /* gScriptShared.items */
typedef struct {
    char unk00[0x14];
    short unk14, unk16;
} ScriptQueue;
extern ScriptQueue data_0218f034;       /* gScriptShared + 0x3100 */

extern int Script_CountFrame(void);
extern int ScriptObject_GetValue(ScriptObjectState *object, int index);
extern int ScriptObject_ReadOperand(ScriptObjectState *object, int mode, int operand);
extern int ScriptObject_WriteLocalValue(ScriptObjectState *object, int index, u32 value); /* writes 16 bits */
extern int Script_SetRequestFlags(int request);     /* queues a request on the current script */

#endif /* GAME_SCRIPT_STATE_H_ */
