#ifndef GAME_SOUND_PLAYBACK_H_
#define GAME_SOUND_PLAYBACK_H_

#include "game/sound_entry.h"

/* Play sound entries, adjust volume and tempo and update playback. */

/* With a nonzero idArg, return one if the waiting entries have reached the limit. */
extern int Sound_StepLinearRamp(SoundRamp *a);

#endif /* GAME_SOUND_PLAYBACK_H_ */
