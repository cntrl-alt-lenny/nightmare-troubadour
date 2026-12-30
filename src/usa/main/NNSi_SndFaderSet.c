#include "../game/library_objects.h"
#include <nnsys/snd.h>

void NNSi_SndFaderSet(void *fader, int target, int frames) {
    SndFader *self = fader;

    self->start = NNSi_SndFaderGet(self);
    self->target = target;
    self->frameCount = frames;
    self->frame = 0;
}
