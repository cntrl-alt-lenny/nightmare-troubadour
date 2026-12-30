/* Step functions for the scene, duel and turn. */
#ifndef GAME_OV020_STEPS_H_
#define GAME_OV020_STEPS_H_

typedef int (*Ov020Step)(void);

extern Ov020Step gOv020_TurnSteps[];

#endif
