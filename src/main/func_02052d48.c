typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct WmEvent WmEvent;
typedef void (*WmCallback)(WmEvent *event);

struct WmEvent {
    u16 command;
    u16 error;
    union {
        struct {
            u16 state;
            u16 port;
            void *buffer;
            void *data;
            u16 length;
            u16 aid;
            u8 pad14[6];
            u16 sequence;
            void *arg;
            u16 ownAid;
        } port;
        struct {
            u8 pad4[0x18];
            WmCallback callback;
        } sent;
        struct {
            u16 state;
            u16 unk6;
            void *received;
        } packet;
        struct {
            u8 pad4[4];
            u16 state;
            u8 mac[6];
            u16 aid;
            u16 unk12;
            u8 ssid[0x18];
        } parent;
        struct {
            u8 pad4[4];
            u16 state;
            u8 mac[6];
            u16 aid;
        } connect;
    } u;
};

typedef struct {
    u8 pad0[0x46];
    u16 receivedSize;
} WmStatus;

typedef struct {
    void *unk0;
    WmStatus *status;
    u8 pad8[8];
    WmEvent *eventBuffer;
    u16 unk14;
    u16 skipStatusInvalidate;
    WmCallback callbacks[41];
    WmCallback indicationCallback;
    WmCallback portCallbacks[16];
    void *portArgs[16];
} WmSystemWork;

typedef union {
    short s;
    u16 u;
} FillValue;

extern WmSystemWork *gWmSystemWork;
extern u16 gWmInitialized;
extern WmEvent data_021b584c;
extern u8 data_021b5860[6];
extern u8 data_021b5870[0x18];

extern void DC_InvalidateRange(void *p, unsigned int size);
extern void OS_HaltForever(void);
extern int func_02053384(void);
extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);
extern void MIi_CpuCopy16(const void *src, void *dst, int size);
extern void MIi_CpuClear16(unsigned short value, void *dst, int size);
extern void WmClearFifoRecvFlag(void);
extern void DC_StoreRange(const void *start, u32 size);

void func_02052d48(int tag, WmEvent *event, int flag) {
    u16 state;
    u16 aid;
    u16 ownAid;
    void *mac;
    void *ssid;
    u16 i;

    if (flag != 0) {
        return;
    }
    DC_InvalidateRange(gWmSystemWork->eventBuffer, 0x100);
    if (gWmSystemWork->skipStatusInvalidate == 0) {
        DC_InvalidateRange(gWmSystemWork->status, 0x800);
    }
    if (event != gWmSystemWork->eventBuffer) {
        DC_InvalidateRange(event, 0x100);
    }
    if (event->command >= 41) {
        if (event->command == 0x80) {
            if (event->error == 0x13) {
                OS_HaltForever();
            }
            if (gWmSystemWork->indicationCallback) {
                gWmSystemWork->indicationCallback(event);
            }
        } else if (event->command == 0x82) {
            if (gWmSystemWork->portCallbacks[event->u.port.port]) {
                event->u.port.arg = gWmSystemWork->portArgs[event->u.port.port];
                DC_InvalidateRange(event->u.port.buffer, gWmSystemWork->status->receivedSize);
                gWmSystemWork->portCallbacks[event->u.port.port](event);
            }
        } else if (event->command == 0x81) {
            event->command = 15;
            if (event->u.sent.callback) {
                event->u.sent.callback(event);
            }
        }
    } else {
        if (event->command == 14 &&
            (event->u.packet.state == 11 || event->u.packet.state == 12) &&
            event->error == 0) {
            DC_InvalidateRange(event->u.packet.received, gWmSystemWork->status->receivedSize);
        }
        if (event->command == 2 && event->error == 0) {
            WmCallback callback = gWmSystemWork->callbacks[event->command];

            func_02053384();
            if (callback) {
                callback(event);
            }
            return;
        }
        if (gWmSystemWork->callbacks[event->command]) {
            gWmSystemWork->callbacks[event->command](event);
            if (gWmInitialized == 0) {
                return;
            }
        }
        if (event->command == 8 || event->command == 12) {
            if (event->command == 8) {
                mac = event->u.parent.mac;
                ssid = event->u.parent.ssid;
                state = event->u.parent.state;
                aid = event->u.parent.aid;
                ownAid = 0;
            } else if (event->command == 12) {
                aid = 0;
                state = event->u.connect.state;
                mac = event->u.connect.mac;
                ownAid = event->u.connect.aid;
                ssid = 0;
            }
            if (state == 7 || state == 9) {
                data_021b584c.command = 0x82;
                data_021b584c.error = 0;
                data_021b584c.u.port.state = state;
                data_021b584c.u.port.buffer = 0;
                data_021b584c.u.port.data = 0;
                data_021b584c.u.port.length = 0;
                data_021b584c.u.port.aid = aid;
                data_021b584c.u.port.ownAid = ownAid;
                data_021b584c.u.port.sequence = 0xffff;
                MI_CpuCopyBytes(mac, data_021b5860, 6);
                if (ssid) {
                    MIi_CpuCopy16(ssid, data_021b5870, 0x18);
                } else {
                    FillValue fill;

                    fill.s = 0;
                    MIi_CpuClear16(fill.u, data_021b5870, 0x18);
                }
                for (i = 0; i < 16; i++) {
                    data_021b584c.u.port.port = i;
                    if (gWmSystemWork->portCallbacks[i]) {
                        data_021b584c.u.port.arg = gWmSystemWork->portArgs[i];
                        gWmSystemWork->portCallbacks[i](&data_021b584c);
                    }
                }
            }
        }
    }
    DC_InvalidateRange(gWmSystemWork->eventBuffer, 0x100);
    WmClearFifoRecvFlag();
    if (event != gWmSystemWork->eventBuffer) {
        event->command |= 0x8000;
        DC_StoreRange(event, 0x100);
    }
}
