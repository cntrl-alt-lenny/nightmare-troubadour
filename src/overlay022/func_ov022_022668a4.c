typedef unsigned short u16;
typedef unsigned int u32;
typedef int BOOL;

typedef struct {
    char pad0[0x40];
    int unk40;
    char pad44[4];
    int unk48;
} UnkOv022_02267e44;

struct SoundEntry;

extern UnkOv022_02267e44 data_ov022_02267e44;

extern BOOL Wireless_Send(int channel, void *buffer, int size);
extern struct SoundEntry *Sound_PlayEffect(u32 id, int slot, int value, int flags);

void func_ov022_022668a4(void) {
    u16 packet;

    data_ov022_02267e44.unk40 = 1;
    data_ov022_02267e44.unk48 = 4;
    packet = 0xa;
    Wireless_Send(6, &packet, sizeof(packet));
    Sound_PlayEffect(0x42, -1, 0, 1);
}
