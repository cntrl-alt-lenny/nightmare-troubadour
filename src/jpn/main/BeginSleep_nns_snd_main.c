#include "../game/sound_capture.h"
#include "../game/sound_commands.h"

void BeginSleep_nns_snd_main(void *arg) {
    int saved;

    func_0203e2e0();
    SND_StopTimer(0, 0, 0, 0);
    saved = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    SND_WaitForCommandProc(saved);
}
