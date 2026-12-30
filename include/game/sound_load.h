#ifndef GAME_SOUND_LOAD_H_
#define GAME_SOUND_LOAD_H_

#include "game/sound_entry.h"
#include <nitro/os_thread_queue.h>

/* Queue sound data and manage the load thread. */

/* Set up the block list, read slots and load requests. */
extern int Sound_LoadGroup(SoundLoadRequest *request, int groupNo, int flags);

#endif /* GAME_SOUND_LOAD_H_ */
