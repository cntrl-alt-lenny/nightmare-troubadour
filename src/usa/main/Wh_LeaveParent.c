#include "../game/wireless_library.h"
#include "game/wireless.h"
#include "game/wm_records.h"

typedef int BOOL;

#define FALSE 0
#define TRUE 1


void Wh_OnParentLeft(union WmEvent *arg);
void Wh_Reset(void);

void Wh_SetState(int state);

void Wh_SetError(int code);

/* Leaves the parent. */
BOOL Wh_LeaveParent(void) {
    int result;
    Wh_SetState(WH_SYSSTATE_BUSY);
    result = WM_Disconnect(Wh_OnParentLeft, 0);
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    Wh_SetError(result);
    Wh_Reset();
    return FALSE;
}
