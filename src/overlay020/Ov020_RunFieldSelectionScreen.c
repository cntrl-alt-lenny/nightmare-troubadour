#include "game/ov020_screen_command.h"
#include "game/ov020_screen.h"
#include "game/ov020_field.h"
#include "game/ov020_turn.h"
#include "game/ov020_prompt.h"
#include "game/ov020_field_selection.h"

enum { SCREEN_FIELD_SELECTION = 3 };

int Ov020_RunFieldSelectionScreen(void) {
    if (Ov020_IsScreenCommandBusy(SCREEN_FIELD_SELECTION) != 0) {
        return 1;
    }
    if (DUEL.selectionKind != 0) {
        if (DUEL.selectionActive == 0) {
            DUEL.selectionActive = 1;
            Ov020_StartScreenCommand(SCREEN_FIELD_SELECTION, 0, 0, 0);
        }
        return 1;
    }
    DUEL.selectionActive = 0;
    return 0;
}
