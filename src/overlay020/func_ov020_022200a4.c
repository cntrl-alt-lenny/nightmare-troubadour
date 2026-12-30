typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[0x4c8];
    int eventCount;
} UnkState;

typedef struct {
    u32 unk0_0 : 14;
    u32 countsAsDestroyed : 1;
    u32 unk0_15 : 3;
    u32 destination : 4;
    u32 unk0_22 : 10;
} UnkDeparture;

typedef struct {
    u32 unk0_0 : 8;
    u32 player : 1;
    u32 unk0_9 : 7;
    u32 bit16 : 1;
    u32 unk0_17 : 15;
} UnkEventDetail;

typedef struct {
    u32 unk0_0 : 21;
    u32 target : 1;
    u32 unk0_22 : 10;
} UnkDamage;

typedef struct {
    char pad0[0x9b0];
    int turnPlayer;
} Unk_0228204c;

typedef struct {
    int unk0;
    int localPlayer;
} Ov020DuelInfo;

typedef struct {
    int player;
} Ov020Battle;

extern UnkState data_ov020_02280274;
extern u8 data_ov020_02280744[];
extern u32 data_ov020_02280764[];
extern Unk_0228204c data_ov020_0228204c;
extern Ov020DuelInfo gOv020_DuelInfo;
extern Ov020Battle gOv020_Battle;
extern char data_ov020_0227e064[];

extern void Ov020_CopyDialogText(char *destination, unsigned int text);
extern void Ov020_AppendDialogText(char *destination, unsigned int text);

void func_ov020_022200a4(char *prompt) {
    int message = 0;
    int event;
    u32 details;

    *prompt = 0;
    if (data_ov020_02280274.eventCount != 0) {
        event = data_ov020_02280744[data_ov020_02280274.eventCount - 1];
        details = data_ov020_02280764[data_ov020_02280274.eventCount - 1];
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
            if (data_ov020_0228204c.turnPlayer != gOv020_DuelInfo.localPlayer) {
                Ov020_CopyDialogText(prompt, 0x110);
            }
            break;
        case 5:
            if (data_ov020_0228204c.turnPlayer != gOv020_DuelInfo.localPlayer) {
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
            UnkEventDetail *selection = (UnkEventDetail *)&details;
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
            Ov020_CopyDialogText(prompt, 0xb9 + (((UnkDamage *)&details)->target == (gOv020_DuelInfo.localPlayer ^ 1)));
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
            Ov020_CopyDialogText(prompt, 0xbd + (((UnkEventDetail *)&details)->bit16 == (gOv020_DuelInfo.localPlayer ^ 1)));
            break;
        case 24:
            Ov020_CopyDialogText(prompt, 0xc4);
            break;
        case 25:
            Ov020_CopyDialogText(prompt, 0xc5 + (((UnkEventDetail *)&details)->player == (gOv020_DuelInfo.localPlayer ^ 1)));
            break;
        case 27: {
            UnkEventDetail *selection = (UnkEventDetail *)&details;
            UnkDeparture *departure = (UnkDeparture *)selection;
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
            Ov020_CopyDialogText(prompt, 0xc9 + (((UnkEventDetail *)&details)->player == (gOv020_DuelInfo.localPlayer ^ 1)));
            break;
        case 30:
            Ov020_CopyDialogText(prompt, 0xcb);
            break;
        }
        if (*(u16 *)prompt != 0) {
            Ov020_AppendDialogText(prompt, (unsigned int)data_ov020_0227e064);
        }
    }
    Ov020_AppendDialogText(prompt, 0x10d);
}
