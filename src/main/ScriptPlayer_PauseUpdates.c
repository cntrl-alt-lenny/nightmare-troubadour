#include "game/script_objects.h"

extern ScriptPlayer gScriptPlayer;

/* Pause the slot and keep drawing the other scripts. */
int ScriptPlayer_PauseUpdates(Script *slot) {
    ScriptPlayer *player = &gScriptPlayer;
    if (player->state != PLAYER_RUNNING) {
        return 1;
    }
    if (slot->commands == 0) {
        return 0;
    }
    slot->paused = 1;
    player->state = PLAYER_DRAW_ONLY;
    return 1;
}
