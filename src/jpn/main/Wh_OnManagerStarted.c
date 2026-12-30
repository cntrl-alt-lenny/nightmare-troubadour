#include "../game/wireless_library.h"
#include "game/wireless.h"
#include "game/wm_records.h"


void Wh_OnIndication(union WmEvent *event);

void Wh_SetState(int state);

void Wh_SetError(int code);

void Wh_OnManagerStarted(union WmEvent *event) {
    int result;
    if (event->head.error != WM_ERRCODE_SUCCESS) {
        Wh_SetError(event->head.error);
        Wh_SetState(WH_SYSSTATE_FATAL);
        return;
    }
    result = WM_SetIndCallback(Wh_OnIndication);
    if (result != WM_ERRCODE_SUCCESS) {
        Wh_SetError(result);
        Wh_SetState(WH_SYSSTATE_FATAL);
        return;
    }
    Wh_SetState(WH_SYSSTATE_IDLE);
}
