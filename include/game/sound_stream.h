#ifndef GAME_SOUND_STREAM_H_
#define GAME_SOUND_STREAM_H_

#include "game/sound.h"

/* Read, refill and play sound streams. */

extern int Sound_DecodeAdpcmSamples(SoundStreamPlayer *self, void **buffers, int index);
extern int func_02032a88(SoundStreamPlayer *self, int index);
extern int Sound_ReadStreamPcm(SoundStreamPlayer *self, void **buffers, int index);

#endif /* GAME_SOUND_STREAM_H_ */
