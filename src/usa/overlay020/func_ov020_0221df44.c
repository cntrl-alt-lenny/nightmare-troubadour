#include "../game/ov020_battle.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel_info.h"
#include "../game/ov020_event_detail.h"
#include "../game/ov020_turn_view.h"

extern u8 data_ov020_0227e364[];
extern char data_ov020_0227bcc0[];

extern void Ov020_CopyDialogText(char *destination, unsigned int text);
extern void Ov020_AppendDialogText(char *destination, unsigned int text);

void func_ov020_0221df44(char *prompt) {
    int message = 0;
    int event;
    u32 details;

    *prompt = 0;
    if (gOv020_Chain.eventCount != 0) {
        event = data_ov020_0227e364[gOv020_Chain.eventCount - 1];
        details = gOv020_Chain_EventDetails[gOv020_Chain.eventCount - 1].raw;
        switch (event) {
        case 1:
            Ov020_CopyDialogText(prompt, 0x3e);
            break;
        case 2:
            Ov020_CopyDialogText(prompt, 0x3f);
            break;
        case 3:
        case 4:
            Ov020_CopyDialogText(prompt, 0x40);
            break;
        case 23:
            if (data_ov020_0227fc6c.turnPlayer != gOv020_DuelInfo.localPlayer) {
                Ov020_CopyDialogText(prompt, 0x110);
            }
            break;
        case 5:
            if (data_ov020_0227fc6c.turnPlayer != gOv020_DuelInfo.localPlayer) {
                Ov020_CopyDialogText(prompt, 0xfb);
            } else {
                Ov020_CopyDialogText(prompt, 0x43);
            }
            break;
        case 6:
        case 7:
        case 8:
        case 9:
        case 10: {
            Ov020EventDetail *selection = (Ov020EventDetail *)&details;
            switch (event) {
            case 6:
                message = 0xfc;
                break;
            case 7:
                message = 0xfe;
                break;
            case 8:
                message = 0x100;
                break;
            case 9:
                message = 0xaf;
                break;
            case 10:
                message = 0x9f;
                break;
            }
            Ov020_CopyDialogText(prompt, message + (selection->player == (gOv020_DuelInfo.localPlayer ^ 1)));
            break;
        }
        case 18:
            Ov020_CopyDialogText(prompt, 0xb6 + (gOv020_Battle.player == (gOv020_DuelInfo.localPlayer ^ 1)));
            break;
        case 19:
            Ov020_CopyDialogText(prompt, 0x9a);
            break;
        case 20:
            Ov020_CopyDialogText(prompt, 0xb1);
            break;
        case 13:
            Ov020_CopyDialogText(prompt, 0x10a);
            break;
        case 14:
            Ov020_CopyDialogText(prompt, 0x105);
            break;
        case 15:
            Ov020_CopyDialogText(prompt, 0xb9 + (((DamageEvent *)&details)->bits.target == (gOv020_DuelInfo.localPlayer ^ 1)));
            break;
        case 22:
            Ov020_CopyDialogText(prompt, 0xb8);
            break;
        case 11:
            Ov020_CopyDialogText(prompt, 0xb2);
            break;
        case 12:
            Ov020_CopyDialogText(prompt, 0xb3);
            break;
        case 16:
            Ov020_CopyDialogText(prompt, 0xbd + (((Ov020EventDetail *)&details)->unk0_16 == (gOv020_DuelInfo.localPlayer ^ 1)));
            break;
        case 24:
            Ov020_CopyDialogText(prompt, 0xc4);
            break;
        case 25:
            Ov020_CopyDialogText(prompt, 0xc5 + (((Ov020EventDetail *)&details)->player == (gOv020_DuelInfo.localPlayer ^ 1)));
            break;
        case 27: {
            Ov020EventDetail *selection = (Ov020EventDetail *)&details;
            SlotDepartureEvent *departure = &selection->departure;
            if (departure->countsAsDestroyed) {
                Ov020_CopyDialogText(prompt, 0x10b);
            } else {
                switch (departure->destination) {
                case 11:
                    Ov020_CopyDialogText(prompt, 0xc7);
                    break;
                case 14:
                    Ov020_CopyDialogText(prompt, 0x10c);
                    break;
                }
            }
            break;
        }
        case 28:
            Ov020_CopyDialogText(prompt, 0xc8);
            break;
        case 29:
            Ov020_CopyDialogText(prompt, 0xc9 + (((Ov020EventDetail *)&details)->player == (gOv020_DuelInfo.localPlayer ^ 1)));
            break;
        case 30:
            Ov020_CopyDialogText(prompt, 0xcb);
            break;
        }
        if (*(u16 *)prompt != 0) {
            Ov020_AppendDialogText(prompt, (unsigned int)data_ov020_0227bcc0);
        }
    }
    Ov020_AppendDialogText(prompt, 0x10d);
}
