#include "../game/sound_player_data.h"
#include "../game/sound_capture.h"

void StrmCallback(SndStrm *strm, int status) {
    int blockSize = (unsigned int)strm->bufferSize / strm->interval;
    int blockOffset = blockSize * strm->curBlock;
    int i;

    for (i = 0; i < strm->channelCount; i++) {
        int buffer = gNNS_SndStrmChannels[strm->channelNo[i]].buffer;

        gSndStrmBufferPointers[i] = (void *)(buffer + blockOffset);
    }
    strm->callback(status, strm->channelCount, gSndStrmBufferPointers, blockSize, strm->format,
                   strm->callbackArg);
    strm->curBlock = strm->curBlock + 1;
    if (strm->curBlock >= strm->interval) {
        strm->curBlock = 0;
    }
}
