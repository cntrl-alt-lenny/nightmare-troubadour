#include "game/script_player.h"

extern Script data_0218a734[];

int Script_SetRequestFlags(int request) {
    Script *script = &data_0218a734[gScriptPlayer.current];

    script->requests |= request;
    return script->commands != 0;
}
