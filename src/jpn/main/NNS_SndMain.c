#include "../game/sequence_player.h"
#include "../game/sound_capture.h"
#include "../game/sound_commands.h"
#include "../game/sound_files.h"

extern void func_0203d7a0(void);

void NNS_SndMain(void) {
    int i = 0;
    while (SND_RecvCommandReply(i) != 0) {
    }
    func_0203d7a0();
    func_0203e43c();
    NNSi_SndArcStrmMain();
    SND_FlushCommand(0);
}
