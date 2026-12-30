typedef unsigned short u16;
typedef unsigned char u8;

typedef struct {
    u8 pad0[0x4c0];
    int unk4c0;
    int unk4c4;
    int unk4c8;
    int unk4cc;
    u8 pad4d0[0xac];
    int unk57c;
} UnkState;

typedef struct {
    u8 pad0[0x9b0];
    int unk9b0;
    u8 pad9b4[0x14];
    int unk9c8;
} Unk_0228204c;

typedef struct {
    int unk0;
    int unk4;
} Ov020DuelInfo;

extern UnkState data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;
extern Ov020DuelInfo gOv020_DuelInfo;
extern void Ov020_SendLinkMessage(int message, int header, void *payload, int bytes);

void Ov020_BeginEventGroup(void) {
    u16 request;

    if (data_ov020_02280274.unk4cc != 0) {
        return;
    }
    if (data_ov020_0228204c.unk9c8 == 0 || data_ov020_0228204c.unk9b0 == gOv020_DuelInfo.unk4) {
        if (data_ov020_02280274.unk4c0++ != 0) {
            return;
        }
        data_ov020_02280274.unk4c8 = 0;
        data_ov020_02280274.unk57c = 0;
        data_ov020_02280274.unk4c4++;
    } else {
        request = 1;
        Ov020_SendLinkMessage(10, -1, &request, sizeof(request));
    }
}
