typedef struct {
    int wasLocked;
    int irq;
} CartridgeLock;

typedef struct {
    int first;
    int second;
} CartridgeAccessCycle;

typedef struct {
    unsigned short infoIsReady;
    unsigned short lockId;
} CartridgeWork;

typedef struct {
    unsigned short moduleId;
    unsigned char unk02[3];
    unsigned char unk05;
    unsigned short makerCode;
    unsigned int gameCode;
} CartridgeInfo;

typedef struct {
    unsigned char pad00[0xac];
    unsigned int gameCode;
    unsigned short makerCode;
    unsigned char padb2[3];
    unsigned char unkb5[3];
    unsigned char padb8[6];
    unsigned short moduleId;
} CartridgeHeader;

#define REG_POSTFLG (*(volatile unsigned short *)0x04000300)
#define REG_IME (*(volatile unsigned short *)0x04000208)
#define REG_EXMEMCNT (*(volatile unsigned short *)0x04000204)
#define CARTRIDGE_INFO ((CartridgeInfo *)0x027ffc30)

extern int data_021b6324;
extern CartridgeWork gCtrdgInitState;
extern CartridgeHeader data_021b6340;
extern unsigned char data_021b6344[];

extern unsigned int OS_SetIrqMask(unsigned int value);
extern void Cartridge_WaitForLock(int lockId, CartridgeLock *lock);
extern void CTRDGi_ChangeLatestAccessCycle(int *out);
extern void DC_InvalidateRange(void *p, unsigned int size);
extern void MI_DmaCopy16(unsigned int dmaNo, const void *src, void *dest, unsigned int size);
extern int CTRDGi_RestoreAccessCycle(CartridgeAccessCycle *self);
extern void CTRDGi_UnlockByProcessor(int lockId, int *lock);
extern void Copy32(const void *src, void *dst, unsigned int size);
extern void func_020490ec(void);
extern void Cartridge_SendFifoWord(int arg);
extern void WaitByLoop(int count);

void func_0205549c(void) {
    CartridgeLock lock;
    CartridgeAccessCycle previous;
    unsigned int oldMask;
    int priority;
    unsigned short ime;
    int i;

    CartridgeInfo *info = CARTRIDGE_INFO;
    if (data_021b6324 != 0) {
        return;
    }
    data_021b6324 = 1;
    if ((REG_POSTFLG & 1) == 0) {
        return;
    }
    oldMask = OS_SetIrqMask(0x40000);
    ime = REG_IME;
    REG_IME = 1;
    Cartridge_WaitForLock(gCtrdgInitState.lockId, &lock);
    priority = (REG_EXMEMCNT & 0x8000) >> 15;
    CTRDGi_ChangeLatestAccessCycle((int *)&previous);
    REG_EXMEMCNT &= ~0x8000;
    DC_InvalidateRange((unsigned char *)&data_021b6340 + 0x80, 0x40);
    MI_DmaCopy16(1, (const void *)0x08000080, (unsigned char *)&data_021b6340 + 0x80, 0x40);
    REG_EXMEMCNT = (REG_EXMEMCNT & ~0x8000) | (priority << 15);
    CTRDGi_RestoreAccessCycle(&previous);
    CTRDGi_UnlockByProcessor(gCtrdgInitState.lockId, (int *)&lock);

    CartridgeHeader *header = &data_021b6340;
    info->moduleId = header->moduleId;
    for (i = 0; i < 3; i++) {
        info->unk02[i] = header->unkb5[i];
    }
    info->makerCode = header->makerCode;
    info->gameCode = header->gameCode;

    Copy32((const void *)0xffff0020, data_021b6344, 0x9c);
    func_020490ec();
    Cartridge_SendFifoWord((((unsigned int)&data_021b6340 - 0x02000000) >> 5 << 6) | 1);
    while (gCtrdgInitState.infoIsReady != 1) {
        WaitByLoop(1);
    }
    REG_IME; /* the original reads the register before it writes it */
    REG_IME = ime;
    OS_SetIrqMask(oldMask);
}
