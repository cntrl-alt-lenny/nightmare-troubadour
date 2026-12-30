typedef int BOOL;
typedef unsigned short u16;

struct SoundEntry;

typedef struct {
    char pad0[0x208];
    int unk208;
} UnkOv022_02268e44;

extern UnkOv022_02268e44 data_ov022_02268e44;

extern BOOL Wireless_Send(int channel, void *buffer, int size);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

void func_ov022_022667f4(int value) {
    u16 packet[2];

    data_ov022_02268e44.unk208 = value;
    packet[0] = 0xd;
    packet[1] = value;
    Wireless_Send(6, packet, sizeof(packet));
    Sound_PlayEffect(0x38, -1, 0, 1);
}
