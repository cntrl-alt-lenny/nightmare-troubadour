#include "../game/script_player.h"

extern Script data_02188d74[];

int Script_SetRequestFlags(int request) {
    Script *script = &data_02188d74[gScriptPlayer.current];

    script->requests |= request;
    return script->commands != 0;
}
