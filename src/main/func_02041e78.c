#include "game/library_objects.h"
void func_02041e78(SndArcStrmPlayer *self) {
    if (self->unk148 != 0) {
        *self->unk148 = 0;
        self->unk148 = 0;
    }
    self->active = 0;
    self->startRequested = 0;
    self->playing = 0;
}
