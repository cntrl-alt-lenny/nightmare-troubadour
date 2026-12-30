#include "../game/script_layers.h"

int ScriptPlayer_Update(void) {
    ScriptPlayer *player = &gScriptPlayer;

    switch (player->state) {
    case PLAYER_STOPPED: break;
    case PLAYER_RUNNING: Script_UpdateAll(player); break;
    case PLAYER_DRAW_ONLY: break;
    }
    return 1;
}
