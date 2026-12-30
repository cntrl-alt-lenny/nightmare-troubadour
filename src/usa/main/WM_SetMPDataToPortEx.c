#include "../game/wireless_library.h"
extern void *WMi_GetSystemWork(void);
extern int WMi_CheckStateEx(int count, ...);
extern void DC_InvalidateRange(void *p, unsigned int size);
extern void DC_StoreRange(const void *start, unsigned int size);

int WM_SetMPDataToPortEx(WmCallback callback, void *arg, void *data, int size,
    unsigned short aids, unsigned short port, unsigned short priority) {
    int isParent;
    int maxSize;
    unsigned short peers = 1;
    WmStatus *status = ((WmWork *)WMi_GetSystemWork())->status;
    int result = WMi_CheckStateEx(2, 9, 10);

    if (result != 0) {
        return result;
    }
    DC_InvalidateRange(&status->mpSendSize, sizeof(status->mpSendSize));
    maxSize = status->mpSendSize;
    DC_InvalidateRange(&status->ownAid, sizeof(status->ownAid));
    isParent = status->ownAid == 0 ? 1 : 0;
    if (isParent == 1) {
        DC_InvalidateRange(&status->childAids, sizeof(status->childAids));
        peers = status->childAids;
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
