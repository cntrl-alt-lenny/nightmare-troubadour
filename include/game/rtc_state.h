#ifndef GAME_RTC_STATE_H
#define GAME_RTC_STATE_H

typedef struct {
    int busy;
    void (*callback)(int result, int arg);
    void *out;
    void *out2;
    int arg;
    unsigned int command;
    int pending;
    void (*alarm)(void);
    int result;
} RtcState;

extern RtcState gRtcState;

#endif
