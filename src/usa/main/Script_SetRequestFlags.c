#include "../game/script_player.h"

extern Script data_02188e74[];

int Script_SetRequestFlags(int request) {
    Script *script = &data_02188e74[gScriptPlayer.current];

    script->requests |= request;
    return script->commands != 0;
}
