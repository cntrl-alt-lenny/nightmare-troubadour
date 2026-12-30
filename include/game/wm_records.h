#ifndef GAME_WM_RECORDS_H
#define GAME_WM_RECORDS_H

typedef union WmEvent WmEvent;
typedef void (*WmCallback)(WmEvent *event);

/* WMi_SendCommand starts words at byte 4. */
typedef struct {
    unsigned short command;
    int arguments[63];
} WmCommandBuffer;

/* WM_EVENT_PORT. */
typedef struct {
    unsigned short command;
    unsigned short error;
    unsigned short state;       /* 0x04 */
    unsigned short port;        /* 0x06 */
    void *buffer;               /* 0x08: what was received, in the library's buffer */
    void *data;                 /* 0x0c: the part for this port */
    unsigned short length;      /* 0x10 */
    unsigned short aid;         /* 0x12: whom it is about */
    unsigned char mac[6];       /* 0x14 */
    unsigned short sequence;    /* 0x1a: 0xffff when nothing was received */
    void *arg;                  /* 0x1c: from func_020539a0 */
    unsigned short ownAid;      /* 0x20 */
    unsigned short unk22;
    unsigned char ssid[0x18];   /* 0x24 (guess) */
    char unk3c[0x8];
} WmPortEvent;                  /* 0x44 bytes, cleared in func_020539a0 */

/* WM_COMMAND_START_PARENT: also when children come and go. */
typedef struct {
    unsigned short command;
    unsigned short error;
    unsigned short unk04[2];
    unsigned short state;       /* 0x08 */
    unsigned char mac[6];       /* 0x0a */
    unsigned short aid;         /* 0x10 */
    unsigned short unk12;
    unsigned char ssid[0x18];   /* 0x14 (guess) */
    char unk2c[0x4];
} WmParentEvent;

/* WM_COMMAND_START_CONNECT: also when the connection ends. */
typedef struct {
    unsigned short command;
    unsigned short error;
    unsigned short unk04[2];
    unsigned short state;       /* 0x08 */
    unsigned short aid;         /* 0x0a: this console's */
    char unk0c[0x4];
    unsigned char mac[6];       /* 0x10 */
    unsigned short unk16;
    unsigned short unk18;
} WmConnectEvent;

/* WM_COMMAND_START_MP: also for every exchange of packets. */
typedef struct {
    unsigned short command;
    unsigned short error;
    unsigned short state;       /* 0x04 */
    unsigned short unk06;
    void *received;             /* 0x08: parent: a WmReceivedData */
} WmPacketEvent;

/* WM_COMMAND_DISCONNECT. */
typedef struct {
    unsigned short command;
    unsigned short error;
    unsigned short unk04[3];
    unsigned short aids;        /* 0x0a: disconnected */
} WmDisconnectEvent;

/* WM_COMMAND_SET_MP_DATA, and WM_EVENT_DATA_SENT. */
typedef struct {
    unsigned short command;
    unsigned short error;
    unsigned short unk04[3];
    unsigned short port;        /* 0x0a */
    unsigned short unk0c[7];
    unsigned short sequence;    /* 0x1a */
    WmCallback callback;        /* 0x1c: both from WM_SetMPDataToPortEx */
    union { void *arg; void (*done)(int ok); }; /* 0x20 */
} WmSentEvent;

/* WM_COMMAND_START_SCAN. */
typedef struct {
    unsigned short command;
    unsigned short error;
    unsigned short unk04[2];
    unsigned short state;       /* 0x08 */
    unsigned char mac[6];       /* 0x0a: the parent found */
    unsigned short unk10[3];
    unsigned char unk16[0x20];
    unsigned short infoSize;    /* 0x36 */
    union {
        unsigned int unk38[32];
        struct {
            unsigned short unk38_b, unk02;
            unsigned int gameGroup;
            unsigned char unk08[3], unk43;
        } unk38_c;
    } unk38_d;                     /* 0x38: the parent's game information */
} WmScanEvent;                  /* 0xb8 bytes */

/* WM_COMMAND_START_SCAN_EX. */
typedef struct {
    unsigned short command;
    unsigned short error;
    unsigned short unk04[2];
    unsigned short state;       /* 0x08 */
    char unk0a[0x4];
    unsigned short count;       /* 0x0e: of the networks found */
    char unk10[0x60];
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
        unsigned short command;
        unsigned short error;
        unsigned short state;   /* 0x04: of the indications too */
} WmEventHeader;

typedef struct MeasureCallback {
    unsigned short command, error;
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
    WmConnectEvent connect;
    WmPacketEvent packet;
    WmDisconnectEvent unk00_d;
    WmSentEvent sent;
    WmScanEvent unk00_e;
    WmScanExEvent unk00_f;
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
    union { unsigned char mac[6]; unsigned short macWords[3]; };
    char pad0e[2];
} WmScanParameter;

typedef struct {
    WmScanParameter request;
    unsigned char tail[0x20 - sizeof(WmScanParameter)];
} ScanParam;

#endif
