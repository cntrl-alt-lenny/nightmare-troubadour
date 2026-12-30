#include "../game/script_player.h"

int Script_IsOpen(Script *script) {
    return script->commands != 0;
}
