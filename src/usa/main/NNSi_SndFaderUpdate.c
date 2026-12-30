#include "../game/sequence_player.h"

void NNSi_SndFaderUpdate(SndFader *fader) {
    if (fader->frame < fader->frameCount) {
        fader->frame = fader->frame + 1;
    }
}
