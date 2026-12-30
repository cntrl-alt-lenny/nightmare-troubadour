/* game/wireless_library.h: the wireless library (WM_...) below the wireless helper (wireless.h) and
 * download play (download_play.h). The other processor runs the radio. Offsets are from this game's
 * code. The WM_ERRCODE_ and WM_STATECODE_ names are the ones that the game prints
 * (Wh_GetErrorName.c has a shorter list); all other names are ours. */
#ifndef GAME_WIRELESS_LIBRARY_H_
#define GAME_WIRELESS_LIBRARY_H_

/* What the functions return, and WmEvent's error. */
enum {
    WM_ERRCODE_SUCCESS,
    WM_ERRCODE_FAILED,
    WM_ERRCODE_OPERATING,       /* the command was sent, the callback will tell */
    WM_ERRCODE_ILLEGAL_STATE,
    WM_ERRCODE_WM_DISABLE,
    WM_ERRCODE_NO_DATASET,
    WM_ERRCODE_INVALID_PARAM,
    WM_ERRCODE_NO_CHILD,
    WM_ERRCODE_FIFO_ERROR,
    WM_ERRCODE_TIMEOUT,
    WM_ERRCODE_SEND_QUEUE_FULL
};

/* What an event reports. */
enum {
    WM_STATECODE_PARENT_START = 0,
    WM_STATECODE_BEACON_SENT = 2,
    WM_STATECODE_SCAN_START = 3,
    WM_STATECODE_PARENT_NOT_FOUND = 4,
    WM_STATECODE_PARENT_FOUND = 5,
    WM_STATECODE_CONNECT_START = 6,
    WM_STATECODE_CONNECTED = 7,
    WM_STATECODE_BEACON_LOST = 8,
    WM_STATECODE_DISCONNECTED = 9,
    WM_STATECODE_MP_START = 10,
    WM_STATECODE_MPEND_IND = 11,
    WM_STATECODE_MP_IND = 12,
    WM_STATECODE_MPACK_IND = 13,
    WM_STATECODE_DCF_START = 14,
    WM_STATECODE_DCF_IND = 15,
    WM_STATECODE_BEACON_RECV = 16,
    WM_STATECODE_DISASSOCIATE = 17,
    WM_STATECODE_REASSOCIATE = 18,
    WM_STATECODE_AUTHENTICATE = 19,
    WM_STATECODE_PORT_RECV = 21,
    WM_STATECODE_FIFO_ERROR = 22,
    WM_STATECODE_INFORMATION = 23,
    WM_STATECODE_PORT_INIT = 25, /* func_02052cd4's first call */
    WM_STATECODE_DISCONNECTED_FROM_MYSELF = 26
};

/* The commands, each after the function that sends it. */
enum {
    WM_COMMAND_INITIALIZE = 0,
    WM_COMMAND_RESET = 1,
    WM_COMMAND_END = 2,
    WM_COMMAND_ENABLE = 3,
    WM_COMMAND_DISABLE = 4,
    WM_COMMAND_POWER_ON = 5,
    WM_COMMAND_POWER_OFF = 6,
    WM_COMMAND_SET_PARENT_PARAMETER = 7,
    WM_COMMAND_START_PARENT = 8,
    WM_COMMAND_START_SCAN = 10,
    WM_COMMAND_END_SCAN = 11,
    WM_COMMAND_START_CONNECT = 12,
    WM_COMMAND_DISCONNECT = 13,
    WM_COMMAND_START_MP = 14,
    WM_COMMAND_SET_MP_DATA = 15,
    WM_COMMAND_END_MP = 16,
    WM_COMMAND_SET_DCF_DATA = 18,
    WM_COMMAND_END_DCF = 19,
    WM_COMMAND_SET_WEP_KEY = 20,
    WM_COMMAND_SET_GAME_INFO = 24,
    WM_COMMAND_SET_BEACON_INDICATION = 25,
    WM_COMMAND_SET_LIFE_TIME = 29,
    WM_COMMAND_MEASURE_CHANNEL = 30,
    WM_COMMAND_START_SCAN_EX = 38,
    WM_COMMAND_SET_WEP_KEY_EX = 39,
    WM_COMMAND_COUNT = 41,
    /* Not commands: events that come without one. */
    WM_EVENT_INDICATION = 0x80, /* to the callback of WM_SetIndCallback */
    WM_EVENT_DATA_SENT = 0x81,  /* passed on as WM_COMMAND_SET_MP_DATA */
    WM_EVENT_PORT = 0x82        /* to the callback of func_02052cd4 */
};

/* WmStatus.state. The names are after the functions that ask for the state. */
enum {
    WM_STATE_INITIALIZED = 0,
    WM_STATE_ENABLED = 1,
    WM_STATE_IDLE = 2,          /* WM_StartScan, WMi_StartParentEx, WM_End */
    WM_STATE_PARENT = 7,        /* WM_EndParent */
    WM_STATE_CHILD = 8,
    WM_STATE_PARENT_MP = 9,
    WM_STATE_CHILD_MP = 10,
    WM_STATE_CHILD_DCF = 11
};

#define WM_PORT_COUNT 16

#include "game/wm_records.h"

/* Written by the other processor. */
typedef struct {
    unsigned short state;       /* 0x00: WM_STATE_... */
    unsigned char unk02[0xa];
    int mpStarted;              /* 0x0c: packets are being exchanged */
    char unk10[0x2c];
    unsigned short mpSendSize;  /* 0x3c */
    unsigned short mpReceiveSize; /* 0x3e: from one console */
    unsigned char unk40[6];
    unsigned short receivedSize; /* 0x46: bytes invalidated by func_0205207c */
    char unk48[8];
    void *unk50;
    char pad54[0x32];
    unsigned short unk86;
    char pad88[0x34];
    unsigned short linkLevel;   /* 0xbc */
    char unkbe[4];
    unsigned short unkc2;
    char padc4[0x34];
    unsigned short maxChildren; /* 0xf8 (guess): packets the parent makes room for */
    unsigned char unkfa[0x84];
    unsigned short unk17e;
    unsigned short unk180;
    unsigned short childAids;   /* 0x182: the children connected to this parent */
    unsigned short ownAid, unk186;
    unsigned short isChild;     /* 0x188 (guess): 0 on the parent; may be a child's own aid */
    unsigned char unk18a[4];
    unsigned short unk18e;
    unsigned char pad190[0x670];
} WmStatus;                     /* 0x800 bytes */

typedef struct {
    void *sharedWork; /* 0x00: 0x300 bytes */
    WmStatus *status;           /* 0x04 */
    unsigned int unk08;
    void *unk00c;               /* 0x0c: 0x100 bytes */
    WmEvent *eventBuffer;       /* 0x10: WM_EVENT_BUFFER_SIZE bytes; an event that lies elsewhere
                                 * is in a command buffer, which is free again after it */
    unsigned short dma;         /* 0x14 */
    unsigned short skipStatusInvalidate; /* 0x16 */
    WmCallback callbacks[WM_COMMAND_COUNT]; /* 0x18: by command */
    WmCallback indicationCallback; /* 0xbc */
    WmCallback portCallbacks[WM_PORT_COUNT]; /* 0xc0 */
    void *portArgs[WM_PORT_COUNT]; /* 0x100 */
    char unk140[0xc];
    unsigned int unk14c;
    unsigned short aid;         /* 0x150: this console's */
    char unk152[0xa];
    int unk15c;
} WmWork;                       /* 0x160 bytes */

extern WmWork *gWmSystemWork;
extern unsigned short gWmInitialized;

/* Inner functions. WMi_SendCommand: `count` words follow. Both return WM_ERRCODE_OPERATING or
 * WM_ERRCODE_FIFO_ERROR; the callers also handle a 0. */
void WMi_SetCallbackTable(int index, WmCallback callback);
int WMi_SendCommand(int command, unsigned short count, ...);
void WmClearFifoRecvFlag(void);

int WM_Init(void *memory, unsigned int dma);
int WM_Initialize(void *work, WmCallback callback, int dma);
int WM_Reset(WmCallback callback);
int WM_End(WmCallback callback);
int WM_SetIndCallback(WmCallback callback);
int func_02052cd4(int port, WmCallback callback, void *arg);
int WM_SetParentParameter(WmCallback callback, WmParentParameter *parameter);
int WMi_StartParentEx(WmCallback callback, int option);
int WM_SetGameInfo(WmCallback callback, void *info, unsigned int size, int gameGroup,
    unsigned short groupId, unsigned char flags);
int WM_StartScan(WmCallback callback, WmScanParameter *parameter);
int WM_Disconnect(WmCallback callback, unsigned int aid);

int WM_EndMP(WmCallback callback);
int WM_SetMPDataToPortEx(WmCallback callback, void *arg, void *data, int size,
    unsigned short aids, unsigned short port, unsigned short priority);

#endif /* GAME_WIRELESS_LIBRARY_H_ */
