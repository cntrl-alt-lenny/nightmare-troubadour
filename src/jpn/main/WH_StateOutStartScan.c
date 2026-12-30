#include "game/wm_parent_info.h"
typedef int BOOL;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#include "game/wm_records.h"

typedef void (*TraceFunc)(const char *format, ...);
typedef void (*ScanCallback)(ParentInfo *parent);

extern int gWhState;
extern TraceFunc gWhLog;
extern WmParentBuffer gWhParentInfo;
extern WmParentParameter gWhParentParameters;
extern BOOL data_02186b30;
extern ScanCallback data_02186b40;
extern u16 data_02186b14;
extern const char data_02068ba8[];
extern const char data_02068be0[];
extern const char data_02068bf8[];
extern const char data_02068c10[];

extern void Wh_SetError(int code);
extern void Wh_SetState(int state);
extern BOOL Wh_EndScan(void);
extern BOOL Wh_ScanNextChannel(void);
extern void DC_InvalidateRange(void *p, u32 size);
extern int Wm_IsPictochatBeacon(ParentInfo *beacon);

void WH_StateOutStartScan(WmEvent *event) {
    if (event->unk00_e.error != 0) {
        Wh_SetError(event->unk00_e.error);
        Wh_SetState(9);
        return;
    }
    if (gWhState != 2) {
        if (!Wh_EndScan()) {
            Wh_SetState(9);
        }
        return;
    }
    switch (event->unk00_e.state) {
    case 3:
        return;
    case 4:
        break;
    case 5:
        if (gWhLog) {
            gWhLog(data_02068ba8, event->unk00_e.mac[0], event->unk00_e.mac[1], event->unk00_e.mac[2], event->unk00_e.mac[3], event->unk00_e.mac[4],
                event->unk00_e.mac[5]);
        }
        DC_InvalidateRange(&gWhParentInfo, 0xc0);
        if (data_02186b30 && Wm_IsPictochatBeacon(&gWhParentInfo.parent)) {
            if (gWhLog) {
                gWhLog(data_02068be0);
            }
            if (data_02186b40) {
                data_02186b40(&gWhParentInfo.parent);
            }
            break;
        }
        if (event->unk00_e.infoSize < 8 || event->unk00_e.unk38_d.unk38_c.gameGroup != gWhParentParameters.gameGroup) {
            if (gWhLog) {
                gWhLog(data_02068bf8);
            }
            break;
        }
        if (gWhLog) {
            gWhLog(data_02068c10);
        }
        if (data_02186b40) {
            data_02186b40(&gWhParentInfo.parent);
        }
        if (data_02186b14) {
            if (!Wh_EndScan()) {
                Wh_SetState(9);
            }
            return;
        }
        break;
    }
    if (!Wh_ScanNextChannel()) {
        Wh_SetState(9);
    }
}
