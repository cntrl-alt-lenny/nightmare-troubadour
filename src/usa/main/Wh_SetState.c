#include "../game/wh_messages.h"
#include "../game/wh_names.h"
#include "../game/data_strings.h"

typedef void (*TraceFunc)(const char *format, ...);

extern TraceFunc gWhLog;
extern int gWhState;

#define LOG(args) if (gWhLog) gWhLog args

/* Changes the state. */
void Wh_SetState(int state) {
    LOG((gWhOldStateFormat, gWh_StateNames[gWhState]));
    gWhState = state;
    LOG((gWhNewStateFormat, gWh_StateNames[state]));
}
