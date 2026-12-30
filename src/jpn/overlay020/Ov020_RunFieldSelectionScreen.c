#include "../game/ov020_turn_view.h"
#include "../game/ov020_screen_command.h"
#include "../game/ov020_screen.h"
#include "../game/ov020_field.h"
#include "../game/ov020_turn.h"
#include "../game/ov020_prompt.h"
#include "../game/ov020_field_selection.h"

extern int func_ov020_02255098(int command, int first, int second, int third);

enum { SCREEN_FIELD_SELECTION = 3 };

int Ov020_RunFieldSelectionScreen(void) {
    if (Ov020_IsScreenCommandBusy(SCREEN_FIELD_SELECTION) != 0) {
        return 1;
    }
    if (data_ov020_0227f9cc.selectionKind != 0) {
        if (data_ov020_0227f9cc.selectionActive == 0) {
            data_ov020_0227f9cc.selectionActive = 1;
            func_ov020_02255098(SCREEN_FIELD_SELECTION, 0, 0, 0);
        }
        return 1;
    }
    data_ov020_0227f9cc.selectionActive = 0;
    return 0;
}
