/* game/cartridge_slot.h: the slot for Game Boy Advance cartridges (CTRDG_...).
 *
 * What the slot held at start-up is kept in memory that both processors share. Offsets are from
 * this game's code, the names are ours. */
#ifndef GAME_CARTRIDGE_SLOT_H_
#define GAME_CARTRIDGE_SLOT_H_

#include "game/types.h"

/* Filled by Cartridge_WaitForLock, for CTRDGi_UnlockByProcessor. */
typedef struct {
    int wasLocked;              /* 0x00: this processor had the slot already */
    int irq;                    /* 0x04: from OS_DisableIrq */
} CartridgeLock;

/* The two waiting times in the memory control register, as they were. */
typedef struct {
    int first;                  /* 0x00: bits 2 and 3 */
    int second;                 /* 0x04: bit 4 */
} CartridgeAccessCycle;

/* gCtrdgInitState */
typedef struct {
    unsigned short infoIsReady; /* 0x00: set by CTRDGi_CallbackForInitModuleInfo */
    unsigned short lockId;      /* 0x02 */
} CartridgeWork;

/* The cartridge found at start-up. */
typedef struct {
    unsigned short moduleId;    /* 0x00: 0xffff for an empty slot */
    unsigned char unk02[3];
    unsigned char isCartridge : 1; /* 0x5 (guess): the game code counts */
    unsigned char wasPulledOut : 1; /* the slot did not show the same codes later */
    unsigned char : 6;
    unsigned short makerCode;   /* 0x06 */
    unsigned int gameCode;      /* 0x08 */
} CartridgeInfo;

/* The start of a cartridge. The codes and the fixed value are public knowledge. */
typedef struct {
    unsigned char unk00[0xac];
    unsigned int gameCode;      /* 0xac */
    unsigned short makerCode;   /* 0xb0 */
    unsigned char fixedValue;   /* 0xb2: CARTRIDGE_FIXED_VALUE in every game */
    char unkb3[2];
    unsigned char unkb5[3];     /* 0xb5: copied to unk02 of CartridgeInfo */
    char unkb8[6];
    unsigned short moduleId;    /* 0xbe */
} CartridgeHeader;              /* 0xc0 bytes */

#define CARTRIDGE_FIXED_VALUE 0x96
#define CARTRIDGE_INFO ((CartridgeInfo *)0x027ffc30)

extern CartridgeWork gCtrdgInitState;

void Cartridge_WaitForLock(int lockId, CartridgeLock *lock);
void CTRDGi_UnlockByProcessor(int lockId, int *lock);
void CTRDGi_ChangeLatestAccessCycle(int *previous);
int CTRDGi_RestoreAccessCycle(CartridgeAccessCycle *previous);
int Cartridge_CheckIdentity(void);        /* the slot still shows the codes from start-up */
void Cartridge_SendFifoWord(int word);
void WaitByLoop(int count);

extern void CTRDG_TerminateForPulledOut(void);
extern unsigned int Cartridge_GetNonOptionBit(void);
extern void Cartridge_InitLock(void);
extern void OSi_ReadCardRom32(u32 source, void *destination, int size);

#endif /* GAME_CARTRIDGE_SLOT_H_ */
