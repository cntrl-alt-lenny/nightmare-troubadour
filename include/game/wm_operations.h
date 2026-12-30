#ifndef GAME_WM_OPERATIONS_H_
#define GAME_WM_OPERATIONS_H_

#include "game/wm_records.h"
#include "game/wm_sharing.h"

extern int WM_EndScan(WmCallback callback);
extern unsigned short WM_GetDispersionBeaconPeriod(void);
extern int WM_GetLinkLevel(void);
extern int WM_StartDataSharing(WmDataSharing *sharing, unsigned int port, unsigned int aids,
    int stride, int isDouble);
extern int WmCheckParentParameter(WmParentParameter *p);
extern void *WmGetSharedDataAddress(WmDataSharing *grid, int mask, unsigned char *data, int bits);

#endif /* GAME_WM_OPERATIONS_H_ */
