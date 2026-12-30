#ifndef GAME_SCRIPT_PLAYER_H_
#define GAME_SCRIPT_PLAYER_H_

#include "game/types.h"

enum { SCRIPT_SLOTS = 8, SCRIPT_OBJECTS = 128, SCRIPT_TYPES = 7, SCRIPT_SHARED_VALUES = 32 };

typedef struct {
    int type;
    void *object;
    const void *commands;
} ScriptEntry;
typedef struct Script {
    union {
        u32 flags;
        struct {
            u32 paused : 1, checkEvents : 1, : 30;
        };
    };
    const u32 *commands;            /* zero marks a free slot */
    u32 requests;
    void (*callback)(void *);
    void *arg;
    int count;
    ScriptEntry entries[SCRIPT_OBJECTS];
} Script;                           /* 0x618 bytes */

typedef struct {
    int state, current, users;
    char unk0c[0x8];
    Script slots[SCRIPT_SLOTS];     /* 0x14 */
} ScriptPlayer;                     /* 0x30d4 bytes */
extern ScriptPlayer gScriptPlayer;

extern int ScriptPlayer_Update(void);                     /* updates */
extern int ScriptPlayer_Draw(void);                     /* draws */
extern int ScriptPlayer_SetOption(int option, int value);
extern Script *func_0201ef88(const u32 *commands);
extern int func_0201ee14(Script *script);
extern int Script_Start(Script *script);           /* starts it */
extern int Script_SetCloseCallback(Script *script, void (*callback)(void *), void *arg);
extern int Script_IsOpen(Script *script);           /* is it still open? */
extern void *Script_FindObject(Script *script, int type, int index);      /* finds an object */
extern void ScriptObject_SetValue(void *object, int index, int value);     /* sets a value */
extern int ScriptObject_GetValueThunk(void *object, int index);                  /* gets it */
extern int Script_GetSharedValue(int index);                /* gets it */

int func_02020110(int option, char *value);

char *func_02020100(int index);

extern char *data_0218d048[];

#endif /* GAME_SCRIPT_PLAYER_H_ */
