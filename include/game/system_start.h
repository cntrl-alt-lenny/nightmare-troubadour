#ifndef GAME_SYSTEM_START_H_
#define GAME_SYSTEM_START_H_

#include <nitro/os_lock.h>

extern void *OS_AllocFromArenaLo(unsigned int idx, unsigned int size, unsigned int alignment);
extern unsigned int OS_GetArenaHi(unsigned int idx);
extern unsigned int OS_GetArenaLo(unsigned int idx);
extern void OS_GiveWramToArm7AndStopDma0(void);
extern void OS_InitArena(void);
extern void OS_InitReset(void);
extern int OS_IsRunOnEmulator(void);
extern unsigned short OS_ReadOwnerOfLockWord(OSLockWord *lock);
extern void OS_ResetSystem(unsigned int arg);
extern void OS_SetArenaHi(unsigned int idx, unsigned int v);
extern void OS_SetArenaLo(unsigned int idx, unsigned int v);
extern void OS_SetWramAllocation(unsigned int v);
extern int OS_TryLockCartridge(int lockId);
extern void OSi_AllocateCardBus(void);
extern void OSi_AllocateCartridgeBus(void);
extern void OSi_DoResetSystem(void);
extern int OSi_DoTryLockByWord(unsigned int lockId, OSLockWord *lock, void (*callback)(void),
    int disableFiq);
/* A nonzero disableFiq also disables fast interrupts. */
extern int OSi_DoUnlockByWord(int lockId, OSLockWord *lock, void (*callback)(void), int disableFiq);
extern void OSi_FreeCardBus(void);
extern void OSi_FreeCartridgeBus(void);
extern void OSi_InitVramExclusive(void);
extern void OSi_ReloadRomData(void);
extern void OSi_SendToPxi(int a);
extern void OSi_UnlockVram(unsigned int mask, unsigned int owner);
extern void *Os_GetInitialArenaLow(unsigned int area);
extern int Os_LockCardBus(int lockId);
extern int Os_LockWord(int lockId, OSLockWord *lock, void (*callback)(void));
extern void Os_ReserveTimer(int bit);
extern int Os_UnlockCardBus(int lockId);
extern int func_02047794(unsigned int lockId, OSLockWord *lock, void (*callback)(void),
    int disableFiq);

#endif /* GAME_SYSTEM_START_H_ */
