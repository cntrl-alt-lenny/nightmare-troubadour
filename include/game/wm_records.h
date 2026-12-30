#ifndef GAME_WM_RECORDS_H
#define GAME_WM_RECORDS_H

typedef union WmEvent WmEvent;
typedef void (*WmCallback)(WmEvent *event);

/* WM_EVENT_PORT. */
typedef struct {
    unsigned short unk00;
    unsigned short error;
    unsigned short state;       /* 0x04 */
    unsigned short port;        /* 0x06 */
    void *unk08;
    void *data;                 /* 0x0c: the part for this port */
    unsigned short length;      /* 0x10 */
    unsigned short aid;         /* 0x12: whom it is about */
    char unk14[0x30];
} WmPortEvent;                  /* 0x44 bytes, cleared in func_020539a0 */

/* WM_COMMAND_START_PARENT: also when children come and go. */
typedef struct {
    unsigned short unk00;
    unsigned short error;
    unsigned short unk04[2];
    unsigned short state;       /* 0x08 */
    unsigned char unk0a[6];
    unsigned short aid;         /* 0x10 */
    char unk12[0x1e];
} WmParentEvent;

/* WM_COMMAND_START_CONNECT: also when the connection ends. */
typedef struct {
    unsigned short unk00;
    unsigned short error;
    unsigned short unk04[2];
    unsigned short state;       /* 0x08 */
    unsigned short aid;         /* 0x0a: this console's */
    char unk0c[0xe];
} WmConnectEvent;

/* WM_COMMAND_START_MP: also for every exchange of packets. */
typedef struct {
    unsigned short unk00;
    unsigned short error;
    unsigned short state;       /* 0x04 */
    char unk06[0x6];
} WmPacketEvent;

/* WM_COMMAND_DISCONNECT. */
typedef struct {
    unsigned short unk00;
    unsigned short error;
    char unk04[0x8];
} WmDisconnectEvent;

/* WM_COMMAND_SET_MP_DATA, and WM_EVENT_DATA_SENT. */
typedef struct {
    unsigned short unk00;
    unsigned short error;
    unsigned short unk04[3];
    unsigned short port;        /* 0x0a */
    char unk0c[0x14];
    void (*done)(int ok); /* 0x20 */
} WmSentEvent;

/* WM_COMMAND_START_SCAN. */
typedef struct {
    unsigned short unk00;
    unsigned short error;
    unsigned short unk04[2];
    unsigned short state;       /* 0x08 */
    char unk0a[0x2e];
    union {
        unsigned int unk38[32];
        struct {
            unsigned short unk38_b, unk3a;
            unsigned int gameGroup;
            unsigned char unk40[3], unk43;
        } unk38_c;
    } unk38_d;                     /* 0x38: the parent's game information */
} WmScanEvent;                  /* 0xb8 bytes */

/* WM_COMMAND_START_SCAN_EX. */
typedef struct {
    unsigned short unk00;
    unsigned short error;
    unsigned short unk04[2];
    unsigned short state;       /* 0x08 */
    char unk0a[0x66];
} WmScanExEvent;                /* 0x70 bytes */

typedef struct WirelessReply {
    unsigned short unk00;
    unsigned short error;
    char unk04[0x4];
    unsigned short state;
} WirelessReply;

typedef struct ScanResults {
    unsigned short unk00;
    unsigned short error;
    char unk04[0x4];
    unsigned short state;
    char unk0a[0x66];
} ScanResults;

/* WM_StartParent reports joins and departures. The console number selects a bit. */
typedef struct {
    char unk00[0x12];
} HostNotice;

typedef struct Callback {
        unsigned short unk00;
        unsigned short error;
        unsigned short state;   /* 0x04: of the indications too */
} WmEventHeader;

typedef struct MeasureCallback {
    unsigned short unk00, error;
    unsigned char unk04[4];
    unsigned short channel, load;
} MeasureCallback;

union WmEvent {
    MeasureCallback measured;
    WmEventHeader head;
    WirelessReply unk00;
    HostNotice unk00_b;
    ScanResults unk00_c;
    WmPortEvent port;
    WmParentEvent parent;
    WmConnectEvent unk00_d;
    WmPacketEvent unk00_e;
    WmDisconnectEvent unk00_f;
    WmSentEvent sent;
    WmScanEvent unk00_g;
    WmScanExEvent unk00_h;
};

/* What a parent is told to be: WM_SetParentParameter. */
typedef struct WmParentParameter {
    void *beaconInfo;           /* 0x00 */
    unsigned short beaconInfoSize; /* 0x04 */
    unsigned short unk06;
    unsigned int gameGroup;     /* 0x08 */
    unsigned short groupId;     /* 0x0c: the temporary one */
    unsigned short openToChildren; /* 0x0e: bit 0 of the game information's flags */
    unsigned short maxChildren; /* 0x10 */
    unsigned short unk12;       /* 0x12: bit 1 */
    unsigned short sharesKeys;  /* 0x14: bit 2; both packets grow by it */
    unsigned short unk16;       /* 0x16: bit 3; 1 for download play */
    unsigned short beaconInterval; /* 0x18 */
    unsigned short unk1a[12];
    unsigned short channel;     /* 0x32 */
    unsigned short parentPacketSize; /* 0x34 */
    unsigned short childPacketSize; /* 0x36 */
    unsigned short unk38[4];
} WmParentParameter;            /* 0x40 bytes */

/* WM_StartScan. */
typedef struct WmScanParameter {
    void *foundParent;          /* 0x00: 0xc0 bytes for the parent found */
    unsigned short channel;     /* 0x04 */
    unsigned short time;        /* 0x06 */
    char unk08[0x8];
} WmScanParameter;

#endif
