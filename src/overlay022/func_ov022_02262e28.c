typedef unsigned short u16;
typedef unsigned int u32;
typedef int BOOL;

typedef struct {
    char pad0[0x1fc];
    int unk1fc;
} UnkOv022_02267e44;

struct SoundEntry;

extern UnkOv022_02267e44 data_ov022_02267e44;

extern int func_ov022_02262ea8(void);
extern BOOL Wireless_Send(int channel, void *buffer, int size);
extern struct SoundEntry *Sound_PlayEffect(u32 id, int slot, int value, int flags);

void func_ov022_02262e28(int choice) {
    UnkOv022_02267e44 *scene = &data_ov022_02267e44;
    u16 packet[2];

    if (choice < 0) {
        return;
    }
    if (choice >= 3) {
        choice = func_ov022_02262ea8() + 3;
    }
    if (scene->unk1fc == choice) {
        return;
    }
    packet[0] = 3;
    packet[1] = choice;
    Wireless_Send(3, packet, sizeof(packet));
    scene->unk1fc = choice;
    Sound_PlayEffect(0x38, -1, 0, 1);
}
