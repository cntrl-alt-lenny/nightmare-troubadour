typedef unsigned short u16;
typedef unsigned int u32;
typedef int BOOL;

typedef struct {
    char pad0[0x48];
    int unk48;
} UnkOv022_02267e44;

struct SoundEntry;

extern UnkOv022_02267e44 data_ov022_02267e44;

extern BOOL Wireless_Send(int channel, void *buffer, int size);
extern void func_ov022_022668fc(int isDone);
extern struct SoundEntry *Sound_PlayEffect(u32 id, int slot, int value, int flags);

void func_ov022_022666e4(void) {
    u16 packet[2];

    packet[0] = 0xf;
    packet[1] = 0;
    Wireless_Send(6, packet, sizeof(packet));
    if (data_ov022_02267e44.unk48 == 0xd) {
        func_ov022_022668fc(0);
    }
    Sound_PlayEffect(0x42, -1, 0, 1);
}
