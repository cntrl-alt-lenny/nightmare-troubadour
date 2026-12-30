#include "../game/ov020_status.h"

void func_ov020_0226c35c(Ov020DuelStatus *panel) {
    panel->enabled = 0;
    panel->visible = 0;
    panel->unk58 = 0;
    panel->slide = 0;
    panel->lifePoints[0] = 0;
    panel->lifePoints[1] = 0;
    panel->faceTicks[0] = 0;
    panel->faceTicks[1] = 0;
    panel->faces[0] = 0;
    panel->faces[1] = 0;
    panel->remaining[0] = 0;
    panel->remaining[1] = 0;
    panel->change[0] = 0;
    panel->change[1] = 0;
    panel->changeMode = -1;
    panel->changeTimer = 0;
    panel->turnPlayer = -1;
    panel->playerScale = 0;
    panel->phase = 7;
    panel->resultBanner = 0;
}
