#include <nitro/shared_work.h>
#include "../game/rtc_state.h"

typedef struct {
    int year;
    int month;
    int day;
    int weekday;
} RtcDate;

typedef struct {
    int hour, minute, second;
} RtcTime;

typedef struct {
    int weekday, hour, minute, enabled;
} RtcAlarm;

extern int RtcBCD2HEX(unsigned int bcd);
extern int RTCi_WriteRawStatus2Async(void);

void RtcCommonCallback(int unused, void *payload, int error) {
    unsigned int message = (unsigned int)payload;
    void (*callback)(int, int);
    RtcDate *out;
    RtcTime *time;
    RtcAlarm *alarm;
    int *enabled;
    int result;
    unsigned int type;
    unsigned int status;

    if (error != 0) {
        if (gRtcState.pending != 0) {
            gRtcState.pending = 0;
        }
        if (gRtcState.busy != 0) {
            gRtcState.busy = 0;
        }
        callback = gRtcState.callback;
        if (callback != 0) {
            gRtcState.callback = 0;
            callback(6, gRtcState.arg);
        }
        return;
    }
    type = (unsigned char)((message & 0x7f00) >> 8);
    status = message & 0xff;
    if (type == 0x30) {
        if (gRtcState.alarm != 0) {
            gRtcState.alarm();
        }
        return;
    }
    if (status == 0) {
        result = 0;
        switch (gRtcState.command) {
        case 0:
            out = gRtcState.out;
            out->year = RtcBCD2HEX(RTC_TRANSFER->first.year);
            out->month = RtcBCD2HEX(RTC_TRANSFER->first.date.month);
            out->day = RtcBCD2HEX(RTC_TRANSFER->first.date.day);
            out->weekday = RTC_TRANSFER->first.date.weekday;
            break;
        case 1:
            time = gRtcState.out;
            time->hour = RtcBCD2HEX(RTC_TRANSFER->second.time.hour);
            time->minute = RtcBCD2HEX(RTC_TRANSFER->second.time.minute);
            time->second = RtcBCD2HEX(RTC_TRANSFER->second.time.second);
            break;
        case 2:
            out = gRtcState.out;
            out->year = RtcBCD2HEX(RTC_TRANSFER->first.rawDate & 0xff);
            out->month = RtcBCD2HEX(RTC_TRANSFER->first.date.month);
            out->day = RtcBCD2HEX(RTC_TRANSFER->first.date.day);
            out->weekday = RTC_TRANSFER->first.date.weekday;
            time = gRtcState.out2;
            time->hour = RtcBCD2HEX(RTC_TRANSFER->second.time.hour);
            time->minute = RtcBCD2HEX(RTC_TRANSFER->second.time.minute);
            time->second = RtcBCD2HEX(RTC_TRANSFER->second.time.second);
            break;
        case 6:
            enabled = gRtcState.out;
            switch (RTC_TRANSFER->first.control.status.mode) {
            case 4:
                *enabled = 1;
                break;
            default:
                *enabled = 0;
                break;
            }
            break;
        case 7:
            enabled = gRtcState.out;
            if (RTC_TRANSFER->first.control.status.flag) {
                *enabled = 1;
            } else {
                *enabled = 0;
            }
            break;
        case 8:
            alarm = gRtcState.out;
            alarm->weekday = RTC_TRANSFER->second.alarm.weekday;
            alarm->hour = RtcBCD2HEX(RTC_TRANSFER->second.alarm.hour);
            alarm->minute = RtcBCD2HEX(RTC_TRANSFER->second.alarm.minute);
            alarm->enabled = 0;
            if (RTC_TRANSFER->second.alarm.flag0) {
                alarm->enabled += 1;
            }
            if (RTC_TRANSFER->second.alarm.flag1) {
                alarm->enabled += 2;
            }
            if (RTC_TRANSFER->second.alarm.flag2) {
                alarm->enabled += 4;
            }
            break;
        case 9:
            if (gRtcState.pending == 0) {
                if (*(int *)gRtcState.out == 1) {
                    if (RTC_TRANSFER->first.control.status.mode != 4) {
                        gRtcState.pending++;
                        RTC_TRANSFER->first.control.status.mode = 4;
                        if (RTCi_WriteRawStatus2Async() == 0) {
                            gRtcState.pending = 0;
                            result = 3;
                        }
                    }
                } else {
                    if (RTC_TRANSFER->first.control.status.mode != 0) {
                        gRtcState.pending++;
                        RTC_TRANSFER->first.control.status.mode = 0;
                        if (RTCi_WriteRawStatus2Async() == 0) {
                            gRtcState.pending = 0;
                            result = 3;
                        }
                    }
                }
            } else {
                gRtcState.pending = 0;
            }
            break;
        case 10:
            if (gRtcState.pending == 0) {
                if (*(int *)gRtcState.out == 1) {
                    if (RTC_TRANSFER->first.control.status.flag == 0) {
                        gRtcState.pending++;
                        RTC_TRANSFER->first.control.status.flag = 1;
                        if (RTCi_WriteRawStatus2Async() == 0) {
                            gRtcState.pending = 0;
                            result = 3;
                        }
                    }
                } else {
                    if (RTC_TRANSFER->first.control.status.flag != 0) {
                        gRtcState.pending++;
                        RTC_TRANSFER->first.control.status.flag = 0;
                        if (RTCi_WriteRawStatus2Async() == 0) {
                            gRtcState.pending = 0;
                            result = 3;
                        }
                    }
                }
            } else {
                gRtcState.pending = 0;
            }
            break;
        case 3:
        case 4:
        case 5:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            break;
        default:
            gRtcState.pending = 0;
            result = 4;
            break;
        }
    } else {
        gRtcState.pending = 0;
        switch (status) {
        case 1:
            result = 4;
            break;
        case 2:
            result = 5;
            break;
        case 3:
            result = 1;
            break;
        case 0:
        case 4:
        default:
            result = 6;
            break;
        }
    }
    if (gRtcState.pending == 0) {
        if (gRtcState.busy != 0) {
            gRtcState.busy = 0;
        }
        callback = gRtcState.callback;
        if (callback != 0) {
            gRtcState.callback = 0;
            callback(result, gRtcState.arg);
        }
    }
}
