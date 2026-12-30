#include "../game/wh_messages.h"

#include "game/wireless.h"

typedef unsigned short u16;

typedef void (*TraceFunc)(const char *format, ...);

extern void OS_HaltForever(void);

extern u16 gWhBestChannel;
extern u16 gWhQuietChannels;
extern TraceFunc gWhLog;
extern int gWhState;

#define STOP_UNLESS(exp) ((void)((exp) || (OS_HaltForever(), 0)))
#define LOG(args) if (gWhLog) gWhLog args

short Wh_PickRandomChannel(u16 bitmap);

void Wh_SetState(int state);

/* The channel that was least busy. */
u16 Wh_ChooseChannel(void) {
    STOP_UNLESS(gWhState == WH_SYSSTATE_MEASURECHANNEL);
    Wh_SetState(WH_SYSSTATE_IDLE);
    gWhBestChannel = Wh_PickRandomChannel(gWhQuietChannels);
    LOG((gWhDecidedChannelFormat, gWhBestChannel));
    return gWhBestChannel;
}
