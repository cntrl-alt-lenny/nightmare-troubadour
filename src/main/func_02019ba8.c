typedef unsigned short u16;
typedef unsigned int u32;
typedef int BOOL;

union WmEvent;

typedef void (*WmCallback)(union WmEvent *event);
typedef void (*ReceiveFunc)(u16 aid, void *data, u16 size);

typedef struct {
    unsigned short unk0;
    void *unk4;
    int unk8;
} UnkStruct_020490a0;

extern int gWirelessSendIdle;
extern UnkStruct_020490a0 gWirelessReceiveMutex;
extern UnkStruct_020490a0 gWirelessSendQueueMutex;

extern BOOL Wh_Init(void);
extern int WM_SetIndCallback(WmCallback callback);
extern void Wh_SetReceiver(ReceiveFunc callback);
extern void VBlank_SetWirelessCallback(void (*callback)(void));
extern void Wh_SetGameGroup(u32 gameGroup);
extern void func_020490a0(UnkStruct_020490a0 *p);
extern void Wireless_StartSearch(void);
extern void Wireless_OnIndication(union WmEvent *event);
extern void Wireless_OnReceive(u16 aid, void *data, u16 size);
extern void Wireless_SendNext(void);

void func_02019ba8(void) {
    gWirelessSendIdle = 1;
    Wh_Init();
    WM_SetIndCallback(Wireless_OnIndication);
    Wh_SetReceiver(Wireless_OnReceive);
    VBlank_SetWirelessCallback(Wireless_SendNext);
    Wh_SetGameGroup(0x53);
    func_020490a0(&gWirelessReceiveMutex);
    func_020490a0(&gWirelessSendQueueMutex);
    Wireless_StartSearch();
}
