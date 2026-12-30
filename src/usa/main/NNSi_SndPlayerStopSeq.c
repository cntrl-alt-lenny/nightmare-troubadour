#include "../game/sequence_player.h"
#include <nnsys/snd.h>

/* Stops at once when frames is 0, else fades out and drops the priority to 0. */
void NNSi_SndPlayerStopSeq(SndSeqPlayer *player, int frames) {
    if (player == 0) {
        return;
    }
    if (player->status == SND_SEQPLAYER_STOPPED) {
        return;
    }
    if (frames == 0) {
        ForceStopSeq(player);
        return;
    }
    NNSi_SndFaderSet(&player->fader, 0, frames);
    SetPlayerPriority(player, 0);
    player->status = SND_SEQPLAYER_FADING_OUT;
}
