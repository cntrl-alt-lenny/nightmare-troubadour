typedef unsigned short u16;
typedef unsigned int u32;
typedef int BOOL;

typedef struct {
    char pad0[0x1f4];
    int unk1f4;
    int unk1f8;
    int unk1fc;
} UnkOv022_02267e44;

struct SoundEntry;

extern UnkOv022_02267e44 data_ov022_02267e44;

extern BOOL Wireless_Send(int channel, void *buffer, int size);
extern struct SoundEntry *Sound_PlayEffect(u32 id, int slot, int value, int flags);

void func_ov022_02262d68(void) {
    UnkOv022_02267e44 *scene = &data_ov022_02267e44;
    u16 packet[2];

    scene->unk1f4 = 0;
    packet[0] = 3;
    packet[1] = scene->unk1fc;
    Wireless_Send(3, packet, sizeof(packet));
    Sound_PlayEffect(0x42, -1, 0, 1);
}
