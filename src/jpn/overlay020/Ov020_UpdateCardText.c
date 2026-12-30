#include "../game/ov020_view.h"
#include "../game/script_player.h"
#include "../game/card_text.h"

void Ov020_UpdateCardText(Ov020CardText *view) {
    void *handle;

    if (CardText_Update() == 0) {
        return;
    }
    handle = Script_FindObject(view->script, 3, 0);
    ScriptObject_SetValue(handle, 0, CardText_IsEnabled() != 0);
}
