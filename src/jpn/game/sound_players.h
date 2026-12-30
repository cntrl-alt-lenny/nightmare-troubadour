#ifndef GAME_SOUND_PLAYERS_H_
#define GAME_SOUND_PLAYERS_H_

#include "../game/library_objects.h"

extern unsigned char gSndArcWaveArcHeader[SND_WAVE_ARC_HEADER_SIZE];    /* for reading a header */
extern SndPlayerGroup gNNSi_SndPlayers[];
extern SndSeqPlayer gSndSeqPlayers[16];
extern PmCallback gSndBeginSleepCallback;
extern PmCallback gSndWakeCallbackInfo;

#endif /* GAME_SOUND_PLAYERS_H_ */
