#include "../game/library_objects.h"

int NNSi_SndFaderGet(void *fader) {
    SndFader *self = fader;
    int total = self->frameCount;
    int cur = self->frame;
    int start;

    if (cur >= total) {
        return self->target;
    }
    start = self->start;
    return start + cur * (self->target - start) / total;
}
