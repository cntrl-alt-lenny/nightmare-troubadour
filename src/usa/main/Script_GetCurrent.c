#include "../game/script_player.h"

extern Script data_02188e74[];

Script *Script_GetCurrent(void) {
    return &data_02188e74[gScriptPlayer.current];
}
