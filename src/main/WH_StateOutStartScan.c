typedef int BOOL;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 unk0;
    u16 error;
    u16 pad4[2];
    u16 state;
    u8 mac[6];
    u8 pad10[0x26];
    u16 infoSize;
    u32 unk38;
    u32 gameGroup;
} WmScanEvent;

typedef struct ParentInfo {
    int unk0;
    u8 pad4[0x38];
    u16 gameInfoLength;
    u8 pad3e[6];
    int gameId;
    u8 pad48[8];
    u8 data[0x70];
} ParentInfo;

typedef union {
    u16 words[0x160];
    ParentInfo parent;
} WmParentBuffer;

typedef struct {
    void *beaconInfo;
    u16 beaconInfoSize;
    u16 pad6;
    u32 gameGroup;
    u8 padc[0x34];
} WmParentParameter;

typedef void (*TraceFunc)(const char *format, ...);
typedef void (*ScanCallback)(void *parent);

extern int gWhState;
extern TraceFunc gWhLog;
extern WmParentBuffer gWhParentInfo;
extern WmParentParameter gWhParentParameters;
extern BOOL data_021884f0;
extern ScanCallback data_02188500;
extern u16 data_021884d4;
extern const char data_02069828[];
extern const char data_02069860[];
extern const char data_02069878[];
extern const char data_02069890[];

extern void Wh_SetError(int code);
extern void Wh_SetState(int state);
extern BOOL Wh_EndScan(void);
extern BOOL Wh_ScanNextChannel(void);
extern void DC_InvalidateRange(void *p, u32 size);
extern int Wm_IsPictochatBeacon(ParentInfo *beacon);

void WH_StateOutStartScan(WmScanEvent *event) {
    if (event->error != 0) {
        Wh_SetError(event->error);
        Wh_SetState(9);
        return;
    }
    if (gWhState != 2) {
        if (!Wh_EndScan()) {
            Wh_SetState(9);
        }
        return;
    }
    switch (event->state) {
    case 3:
        return;
    case 4:
        break;
    case 5:
        if (gWhLog) {
            gWhLog(data_02069828, event->mac[0], event->mac[1], event->mac[2], event->mac[3], event->mac[4],
                event->mac[5]);
        }
        DC_InvalidateRange(&gWhParentInfo, 0xc0);
        if (data_021884f0 && Wm_IsPictochatBeacon(&gWhParentInfo.parent)) {
            if (gWhLog) {
                gWhLog(data_02069860);
            }
            if (data_02188500) {
                data_02188500(&gWhParentInfo);
            }
            break;
        }
        if (event->infoSize < 8 || event->gameGroup != gWhParentParameters.gameGroup) {
            if (gWhLog) {
                gWhLog(data_02069878);
            }
            break;
        }
        if (gWhLog) {
            gWhLog(data_02069890);
        }
        if (data_02188500) {
            data_02188500(&gWhParentInfo);
        }
        if (data_021884d4) {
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
