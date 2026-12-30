#include "game/types.h"
#include "game/wireless_library.h"

typedef union {
    short s;
    u16 u;
} FillValue;

extern WmEvent data_021b584c;
extern u8 data_021b5860[6];
extern u8 data_021b5870[0x18];

extern void DC_InvalidateRange(void *p, unsigned int size);
extern void OS_HaltForever(void);
extern int func_02053384(void);
extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);
extern void MIi_CpuCopy16(const void *src, void *dst, int size);
extern void MIi_CpuClear16(unsigned short value, void *dst, int size);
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
    if (event->head.command >= WM_COMMAND_COUNT) {
        if (event->head.command == 0x80) {
            if (event->head.error == 0x13) {
                OS_HaltForever();
            }
            if (gWmSystemWork->indicationCallback) {
                gWmSystemWork->indicationCallback(event);
            }
        } else if (event->head.command == 0x82) {
            if (gWmSystemWork->portCallbacks[event->port.port]) {
                event->port.arg = gWmSystemWork->portArgs[event->port.port];
                DC_InvalidateRange(event->port.buffer, gWmSystemWork->status->receivedSize);
                gWmSystemWork->portCallbacks[event->port.port](event);
            }
        } else if (event->head.command == 0x81) {
            event->head.command = 15;
            if (event->sent.callback) {
                event->sent.callback(event);
            }
        }
    } else {
        if (event->head.command == 14 &&
            (event->packet.state == 11 || event->packet.state == 12) &&
            event->head.error == 0) {
            DC_InvalidateRange(event->packet.received, gWmSystemWork->status->receivedSize);
        }
        if (event->head.command == 2 && event->head.error == 0) {
            WmCallback callback = gWmSystemWork->callbacks[event->head.command];

            func_02053384();
            if (callback) {
                callback(event);
            }
            return;
        }
        if (gWmSystemWork->callbacks[event->head.command]) {
            gWmSystemWork->callbacks[event->head.command](event);
            if (gWmInitialized == 0) {
                return;
            }
        }
        if (event->head.command == 8 || event->head.command == 12) {
            if (event->head.command == 8) {
                mac = event->parent.mac;
                ssid = event->parent.ssid;
                state = event->parent.state;
                aid = event->parent.aid;
                ownAid = 0;
            } else if (event->head.command == 12) {
                aid = 0;
                state = event->connect.state;
                /* The port notification reads the parent layout for both commands. */
                mac = event->parent.mac;
                ownAid = event->parent.aid;
                ssid = 0;
            }
            if (state == 7 || state == 9) {
                data_021b584c.head.command = 0x82;
                data_021b584c.head.error = 0;
                data_021b584c.port.state = state;
                data_021b584c.port.buffer = 0;
                data_021b584c.port.data = 0;
                data_021b584c.port.length = 0;
                data_021b584c.port.aid = aid;
                data_021b584c.port.ownAid = ownAid;
                data_021b584c.port.sequence = 0xffff;
                MI_CpuCopyBytes(mac, data_021b5860, 6);
                if (ssid) {
                    MIi_CpuCopy16(ssid, data_021b5870, 0x18);
                } else {
                    FillValue fill;

                    fill.s = 0;
                    MIi_CpuClear16(fill.u, data_021b5870, 0x18);
                }
                for (i = 0; i < 16; i++) {
                    data_021b584c.port.port = i;
                    if (gWmSystemWork->portCallbacks[i]) {
                        data_021b584c.port.arg = gWmSystemWork->portArgs[i];
                        gWmSystemWork->portCallbacks[i](&data_021b584c);
                    }
                }
            }
        }
    }
    DC_InvalidateRange(gWmSystemWork->eventBuffer, 0x100);
    WmClearFifoRecvFlag();
    if (event != gWmSystemWork->eventBuffer) {
        event->head.command |= 0x8000;
        DC_StoreRange(event, 0x100);
    }
}
