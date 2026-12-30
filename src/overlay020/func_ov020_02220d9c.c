typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x4c8];
    u32 unk4c8;
    u8 pad4cc[4];
    u8 unk4d0[0x20];
    u32 unk4f0[0x20];
} UnkState;

typedef struct {
    u8 pad0[0x9c8];
    int unk9c8;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;

extern void Ov020_SendLinkMessage(int message, int header, void *payload, int bytes);

void func_ov020_02220d9c(int askForReply) {
    u16 packet[98];
    u32 i;
    u32 words;

    if (data_ov020_0228204c.unk9c8 == 0) {
        return;
    }
    words = 0;
    packet[words++] = data_ov020_02280274.unk4c8;
    for (i = 0; i < data_ov020_02280274.unk4c8; i++) {
        u32 value;

        packet[words++] = data_ov020_02280274.unk4d0[i];
        value = data_ov020_02280274.unk4f0[i];
        packet[words++] = value;
        packet[words++] = value >> 16;
    }
    Ov020_SendLinkMessage((u16)(askForReply ? 12 : 11), -1, packet, words * 2);
}
