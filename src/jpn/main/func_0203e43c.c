#include "../game/sequence_player.h"
#include "../game/sound_capture.h"
#include "../game/sound_commands.h"
#include <nnsys/snd.h>

extern void func_0203e340(void);

/* Once a frame, for reverb: moves the volume and stops the capture when the fade out ends. */
void func_0203e43c(void) {
    SndCapture *capture = &gNNSi_SndCaptureState;
    SndFader *fader;
    int volume;

    if (capture->active == 0) {
        return;
    }
    if (capture->type != SND_CAPTURE_REVERB) {
        return;
    }
    fader = &capture->fader;
    NNSi_SndFaderUpdate(fader);
    if (capture->fadingOut != 0) {
        if (NNSi_SndFaderIsFinished(fader) != 0) {
            func_0203e340();
            return;
        }
    }
    volume = NNSi_SndFaderGet(fader) >> 8;
    if (volume == capture->volume) {
        return;
    }
    SND_SetChannelVolume(capture->timerChannels, volume, 0);
    capture->volume = volume;
}
