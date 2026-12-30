/* Record duel events and trigger the effects that respond to them. */
#ifndef GAME_OV020_EVENTS_H_
#define GAME_OV020_EVENTS_H_

typedef union {
    unsigned int packed;
    struct { unsigned int amount : 16, side : 1, : 15; } bits;
} Ov020LifePointEvent;

#include "ov020_effect.h"

/* On a remote turn, starting or ending a group can send a link message. */
void Ov020_BeginEventGroup(void);
void Ov020_EndEventGroup(void);
int Ov020_MatchesArchfiendDieRoll(int id, int roll);

#endif /* GAME_OV020_EVENTS_H_ */
