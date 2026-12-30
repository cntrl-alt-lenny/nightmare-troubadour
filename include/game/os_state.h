#ifndef GAME_OS_STATE_H_
#define GAME_OS_STATE_H_

extern volatile unsigned short gOsiResetReady;    /* OSi_DoResetSystem waits for it */
extern int gOsArenaInitialized;
extern unsigned short gOsiResetInitDone;
extern unsigned short gOsVAlarmAvailable;
extern unsigned long long data_021b30d8;
extern int data_021b30d4;
extern int data_021b30d0;
extern unsigned short gOsReservedTimers;
extern unsigned short gPxiFifoInitialised;

#endif /* GAME_OS_STATE_H_ */
