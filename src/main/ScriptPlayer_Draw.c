#include "game/script_objects.h"

extern ScriptPlayer gScriptPlayer;

int ScriptPlayer_Draw(void) {
    ScriptPlayer *player = &gScriptPlayer;

    switch (player->state) {
    case PLAYER_STOPPED: break;
    case PLAYER_RUNNING:
    case PLAYER_DRAW_ONLY: Script_DrawAll(player); break;
    }
    return 1;
}
