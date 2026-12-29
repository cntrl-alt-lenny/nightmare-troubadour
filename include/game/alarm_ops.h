#ifndef GAME_ALARM_OPS_H_
#define GAME_ALARM_OPS_H_

#include "game/alarm.h"

/* Create, initialise and cancel alarms and count timer ticks. */

extern void OS_CreateAlarm(Alarm *p);
extern void OS_InitVAlarm(void);
extern void OSi_ArrangeTimer(void);
extern void OSi_CountUpTick(void *unused);

#endif /* GAME_ALARM_OPS_H_ */
