#include <nitro/mi.h>
#include "game/types.h"
#include "../game/wireless_library.h"

extern WmEvent data_021b37ac;
extern u8 data_021b37c0[6];
extern u8 data_021b37d0[0x18];

extern void DC_InvalidateRange(void *p, unsigned int size);
extern void OS_HaltForever(void);
extern int func_020526f8(void);
extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);
extern void DC_StoreRange(const void *start, u32 size);

/* The FIFO word for tag 10 is the address of a wireless event. */
void func_020520bc(int tag, void *payload, int flag) {
    WmEvent *event = payload;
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

            func_020526f8();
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
                data_021b37ac.head.command = 0x82;
                data_021b37ac.head.error = 0;
                data_021b37ac.port.state = state;
                data_021b37ac.port.buffer = 0;
                data_021b37ac.port.data = 0;
                data_021b37ac.port.length = 0;
                data_021b37ac.port.aid = aid;
                data_021b37ac.port.ownAid = ownAid;
                data_021b37ac.port.sequence = 0xffff;
                MI_CpuCopyBytes(mac, data_021b37c0, 6);
                if (ssid) {
                    MIi_CpuCopy16(ssid, data_021b37d0, 0x18);
                } else {

                    MI_CpuClear16(data_021b37d0, 0x18);
                }
                for (i = 0; i < 16; i++) {
                    data_021b37ac.port.port = i;
                    if (gWmSystemWork->portCallbacks[i]) {
                        data_021b37ac.port.arg = gWmSystemWork->portArgs[i];
                        gWmSystemWork->portCallbacks[i](&data_021b37ac);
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
