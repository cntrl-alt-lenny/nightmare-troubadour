#include "game/scene2d.h"
#include "game/script_layers.h"
#include "game/script_views.h"

int Script_SendSpriteLists(void) {
    if (ScriptPlayer_GetOption(0)) {
        SpriteList_Send(1);
        SpriteList_Send(2);
        SpriteList_Clear(1);
        SpriteList_Clear(2);
    }
    return 1;
}
