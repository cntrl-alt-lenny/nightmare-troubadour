#ifndef GAME_SCRIPT_LOAD_REQUEST_H_
#define GAME_SCRIPT_LOAD_REQUEST_H_

#include "background_load.h"

/* A file a script object waits for. */
typedef struct ScriptLoadRequest {
    char unk00[0x3c];
} ScriptLoadRequest;                /* 0x3c bytes */

#endif
