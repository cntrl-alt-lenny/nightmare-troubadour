typedef unsigned short u16;
typedef unsigned int u32;
typedef int BOOL;

typedef struct {
    char pad0[0xf4];
    u16 unkf4;
} Unk_020974a8;

typedef struct {
    char pad0[0x48];
    int unk48;
    char pad4c[0xc];
    int unk58;
} UnkOv022_02267e44;

struct SoundEntry;

extern Unk_020974a8 data_020974a8;
extern UnkOv022_02267e44 data_ov022_02267e44;

extern BOOL Wireless_Send(int channel, void *buffer, int size);
extern struct SoundEntry *Sound_PlayEffect(u32 id, int slot, int value, int flags);

void func_ov022_02261508(void) {
    u16 packet[3];

    packet[0] = 1;
    packet[1] = 2;
    packet[2] = data_020974a8.unkf4;
    Wireless_Send(2, packet, sizeof(packet));
    data_ov022_02267e44.unk58 = 0;
    data_ov022_02267e44.unk48--;
    Sound_PlayEffect(0x42, -1, 0, 1);
}
