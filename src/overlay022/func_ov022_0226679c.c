typedef unsigned short u16;
typedef unsigned int u32;
typedef int BOOL;

typedef struct {
    char pad0[0x208];
    int unk208;
    int unk20c;
} UnkOv022_02268e44;

struct SoundEntry;

extern UnkOv022_02268e44 data_ov022_02268e44;

extern BOOL Wireless_Send(int channel, void *buffer, int size);
extern struct SoundEntry *Sound_PlayEffect(u32 id, int slot, int value, int flags);

void func_ov022_0226679c(void) {
    u16 packet[2];

    packet[0] = 0xe;
    packet[1] = data_ov022_02268e44.unk208;
    Wireless_Send(6, packet, sizeof(packet));
    data_ov022_02268e44.unk20c = 1;
    Sound_PlayEffect(0x3a, -1, 0, 1);
}
