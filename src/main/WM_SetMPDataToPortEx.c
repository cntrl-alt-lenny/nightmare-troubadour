typedef void (*WmCallback)(void *event);

typedef struct WmStatus {
    char pad0[0x50];
    void *unk50;
    char pad54[0x32];
    unsigned short unk86;
    char pad88[0xf6];
    unsigned short unk17E;
    char pad180[4];
    unsigned short unk184;
    char pad186[8];
    unsigned short unk18E;
} WmStatus;

typedef struct WmSystemWork {
    char pad0[4];
    WmStatus *unk4;
} WmSystemWork;

extern void *WMi_GetSystemWork(void);
extern int WMi_CheckStateEx(int count, ...);
extern void DC_InvalidateRange(void *p, unsigned int size);
extern void DC_StoreRange(const void *start, unsigned int size);
extern int WMi_SendCommand(int command, int count, ...);

int WM_SetMPDataToPortEx(WmCallback callback, void *arg, void *data, int size,
    unsigned short aids, unsigned short port, unsigned short priority) {
    int isParent;
    int maxSize;
    unsigned short peers = 1;
    WmStatus *status = ((WmSystemWork *)WMi_GetSystemWork())->unk4;
    int result = WMi_CheckStateEx(2, 9, 10);

    if (result != 0) {
        return result;
    }
    DC_InvalidateRange(&status->unk18E, sizeof(status->unk18E));
    maxSize = status->unk18E;
    DC_InvalidateRange(&status->unk184, sizeof(status->unk184));
    isParent = status->unk184 == 0 ? 1 : 0;
    if (isParent == 1) {
        DC_InvalidateRange(&status->unk17E, sizeof(status->unk17E));
        peers = status->unk17E;
        DC_InvalidateRange(&status->unk86, sizeof(status->unk86));
    }
    if (data == 0) {
        return 6;
    }
    if (peers == 0) {
        return 7;
    }
    /* Only two bytes of the pointer are invalidated. */
    DC_InvalidateRange(&status->unk50, 2);
    if (data == status->unk50) {
        return 6;
    }
    if (size + (isParent ? 4 : 2) > maxSize) {
        return 6;
    }
    if (size == 0) {
        return 6;
    }
    DC_StoreRange(data, size);
    result = WMi_SendCommand(15, 7, data, size, aids, port, priority, callback, arg);
    if (result == 0) {
        result = 2;
    }
    return result;
}
