#ifndef GAME_SOUND_CAPTURE_H_
#define GAME_SOUND_CAPTURE_H_

#include "game/library_objects.h"

/* Manage capture, stream channels and wave output. */

extern void AlarmCallback_stream(void *a);
extern void BeginSleep_stream(void *arg);
extern void EndSleep_stream(void *arg);
extern void ForceStopStrm(SndStrm *strm);
extern int NNS_SndLockChannel(int mask);
extern void NNS_SndStrmFreeChannel(SndStrm *stream);
extern void NNS_SndStrmInit(SndStrm *strm);
extern void NNS_SndStrmSetChannelPan(SndStrm *stream, int channel, int pan);
extern int NNS_SndStrmSetup(SndStrm *stream, int format, int waveBuffer, int totalBytes,
    int ticksPerSample, int blocksPerBuffer, SndStrmCallback callback, void *arg);
extern int NNS_SndStrmStart(SndStrm *strm);
extern void NNS_SndStrmStop(SndStrm *strm);
extern void NNS_SndUnlockCapture(unsigned int mask);
extern void NNS_SndUnlockChannel(int n);
extern void NNS_SndWaveOutFreeChannel(unsigned int *p);
extern void NNS_SndWaveOutSetPan(WaveChannel *self, int arg);
extern void NNS_SndWaveOutSetVolume(WaveChannel *self, int arg);
extern void NNS_SndWaveOutStop(WaveChannel *self);
extern void NNSi_SndCaptureBeginSleep(void);
extern void NNSi_SndCaptureEndSleep(void);
extern void NNSi_SndCaptureMain(void);
extern void ShutdownStrm(SndStrm *strm);
extern void StrmCallback(SndStrm *strm, int status);

#endif /* GAME_SOUND_CAPTURE_H_ */
