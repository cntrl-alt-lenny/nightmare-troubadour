#include "game/script_player.h"

extern Script data_0218a734[];

Script *Script_GetCurrent(void) {
    return &data_0218a734[gScriptPlayer.current];
}
