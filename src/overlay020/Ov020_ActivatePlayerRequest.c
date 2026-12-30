typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int randomSeed;
    int localPlayer;
} Ov020DuelInfo;

typedef struct {
    u8 pad0[0x9c8];
    int unk9C8;
    u8 pad9CC[0xa48 - 0x9cc];
    int unka48;
    int unka4c;
    int unka50;
    int unka54;
    int unka58;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x300];
    u32 unk300;
} Unk_0227ff30;

typedef struct {
    u16 unk0;
    u8 unk2[0x10];
} UnkMessage;

extern Ov020DuelInfo gOv020_DuelInfo;
extern Unk_0228204c data_ov020_0228204c;
extern u8 gOv020_RequestValues[];
extern Unk_0227ff30 data_ov020_0227ff30;
extern void Ov020_CopyDuelBytes(void *destination, const void *source, int size);
extern void Ov020_SendLinkMessage(int message, int header, void *payload, int bytes);

void Ov020_ActivatePlayerRequest(void) {
    UnkMessage message;

    data_ov020_0228204c.unka4c = 1;
    data_ov020_0228204c.unka58 = 0;
    data_ov020_0228204c.unka48 = 0;
    if (data_ov020_0228204c.unka50 != (gOv020_DuelInfo.localPlayer ^ 1)) {
        return;
    }
    if (data_ov020_0228204c.unk9C8 == 0) {
        return;
    }
    message.unk0 = data_ov020_0228204c.unka54;
    Ov020_CopyDuelBytes(message.unk2, gOv020_RequestValues, sizeof(message.unk2));
    Ov020_SendLinkMessage(0x1d, -1, &message, sizeof(message));
    data_ov020_0227ff30.unk300 &= ~0x4000;
    data_ov020_0228204c.unka48 = 1;
}
