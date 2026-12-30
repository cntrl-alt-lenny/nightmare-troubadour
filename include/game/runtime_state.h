#ifndef GAME_RUNTIME_STATE_H_
#define GAME_RUNTIME_STATE_H_

#include "game/types.h"

/* Initialise the runtime, seed its random generator, sort arrays and handle termination. */

extern void Runtime_SetRandomSeed(u32 seed);
extern void __call_static_initializers(void);
extern int rand(void);

typedef void (*ctor_fn)(void);
extern ctor_fn ARM9_CTOR_START[];

#endif /* GAME_RUNTIME_STATE_H_ */
