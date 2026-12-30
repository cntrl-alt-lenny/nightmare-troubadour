#ifndef GAME_POWER_STATE_H_
#define GAME_POWER_STATE_H_

struct PmCallback;

extern int gPmLcdOffFrame;
extern struct PmCallback *gPmWakeCallbackList;
extern struct PmCallback *gPmSleepCallbackList;

#endif /* GAME_POWER_STATE_H_ */
