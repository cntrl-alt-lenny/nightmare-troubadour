#include "../game/sequence_player.h"

int NNSi_SndFaderIsFinished(SndFader *fader) {
    return fader->frame >= fader->frameCount;
}
