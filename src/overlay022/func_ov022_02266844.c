typedef unsigned short u16;
typedef unsigned int u32;
typedef int BOOL;

typedef struct {
    char pad0[0x40];
    int unk40;
    char pad44[0x3c];
    int unk80;
} UnkOv022_02267e44;

typedef struct {
    char pad0[0x210];
    int unk210;
} UnkOv022_02268e44;

struct SoundEntry;

extern UnkOv022_02267e44 data_ov022_02267e44;
extern UnkOv022_02268e44 data_ov022_02268e44;

extern BOOL Wireless_Send(int channel, void *buffer, int size);
extern struct SoundEntry *Sound_PlayEffect(u32 id, int slot, int value, int flags);

void func_ov022_02266844(void) {
    u16 packet;

    data_ov022_02267e44.unk80 = 1;
    data_ov022_02267e44.unk40 = 6;
    packet = 0xb;
    Wireless_Send(6, &packet, sizeof(packet));
    data_ov022_02268e44.unk210 = 0;
    Sound_PlayEffect(0x3a, -1, 0, 1);
}
