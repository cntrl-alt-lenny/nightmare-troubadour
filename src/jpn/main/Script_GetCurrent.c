#include "../game/script_player.h"

extern Script data_02188d74[];

Script *Script_GetCurrent(void) {
    return &data_02188d74[gScriptPlayer.current];
}
