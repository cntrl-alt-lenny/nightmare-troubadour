typedef unsigned short u16;
typedef unsigned int u32;

extern u32 data_021ab750;
extern int OS_GetLockID(void);
extern void CARD_LockRom(unsigned short lockId);
extern void CARDi_ReadRom(u32 dmaNo, int src, void *dest, int size, void (*callback)(void *),
        void *arg, int async);
extern void CARD_UnlockRom(unsigned short lockId);
extern void func_02047544(u16 lockId);
extern void DC_StoreRange(const void *start, u32 size);

int func_0202f708(int *pos, int offset, void *buf, int count) {
    int lockId = OS_GetLockID();

    CARD_LockRom(lockId);
    CARDi_ReadRom(data_021ab750, *pos + offset, buf, count, 0, 0, 0);
    CARD_UnlockRom(lockId);
    func_02047544(lockId);
    DC_StoreRange(buf, count);
    return 1;
}
