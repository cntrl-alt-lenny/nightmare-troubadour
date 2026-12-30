#include "../game/ov020_field.h"
#include "../game/ov020_command.h"
#include "../game/ov020_turn.h"

void Ov020_CommandEnterDrawPhase(void) {
    Ov020_EnterPhase(DRAW_PHASE);
}
