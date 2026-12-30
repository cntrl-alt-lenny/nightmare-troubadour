#include "game/wireless.h"

extern int gWhFirstError;
extern int gWhState;

/* Keeps the first error. */
void Wh_SetError(int code) {
    if (gWhState == WH_SYSSTATE_ERROR || gWhState == WH_SYSSTATE_FATAL) return;
    gWhFirstError = code;
}
