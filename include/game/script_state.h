#ifndef GAME_SCRIPT_STATE_H_
#define GAME_SCRIPT_STATE_H_

#include "game/types.h"
#include "script_player.h"

enum { PLAYER_STOPPED, PLAYER_RUNNING, PLAYER_DRAW_ONLY };
enum { OPERAND_NUMBER, OPERAND_VALUE };
enum { SCRIPT_EVENTS = 4, SCRIPT_CALLS = 4, SCRIPT_ITEMS = 256 };

typedef struct ScriptObjectState {
    u32 *pc;
    int unk04;
    short values[32];
    char unk48[0x20];
} ScriptObjectState;

typedef struct {
    char unk00[0x10];
} ScriptItemState;

enum { SCRIPT_LOADS = 0x90 };

#include "script_load_request.h"

typedef struct {
    u32 frame;
    char unk04[0x34a4];
} ScriptShared;                     /* 0x34a8 bytes */
extern ScriptShared gScriptShared;

extern int Script_CountFrame(void);
extern int ScriptObject_GetValue(ScriptObjectState *object, int index);
extern int ScriptObject_ReadOperand(ScriptObjectState *object, int mode, int operand);
extern int ScriptObject_WriteLocalValue(ScriptObjectState *object, int index, u32 value); /* writes 16 bits */
extern int Script_SetRequestFlags(int request);     /* queues a request on the current script */

#endif /* GAME_SCRIPT_STATE_H_ */
