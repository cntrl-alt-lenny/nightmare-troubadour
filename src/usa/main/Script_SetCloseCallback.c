#include "../game/script_player.h"

int Script_SetCloseCallback(Script *script, void (*callback)(void *), void *arg) {
    script->callback = callback;
    script->arg = arg;
    return 1;
}
