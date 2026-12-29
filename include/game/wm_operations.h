#ifndef GAME_WM_OPERATIONS_H_
#define GAME_WM_OPERATIONS_H_

#include "game/wireless_library.h"

/* Control the radio and exchange shared data with other consoles. */

extern int WM_EndScan(WmCallback callback);
extern unsigned short WM_GetDispersionBeaconPeriod(void);
extern int WM_GetLinkLevel(void);
extern int WM_StartDataSharing(WmDataSharing *sharing, unsigned int port, unsigned int aids,
    int stride, int isDouble);
extern int WmCheckParentParameter(WmParentParameter *p);
extern void *WmGetSharedDataAddress(WmDataSharing *grid, int mask, unsigned char *data, int bits);

#endif /* GAME_WM_OPERATIONS_H_ */
