typedef int BOOL;
typedef unsigned short u16;

struct SoundEntry;

typedef struct {
    char pad0[0x48];
    int unk48;
} UnkOv022_02267e44;

typedef struct {
    char pad0[0x18c];
    int unk18c;
} UnkOv022_02268e44;

extern UnkOv022_02267e44 data_ov022_02267e44;
extern UnkOv022_02268e44 data_ov022_02268e44;

extern void func_ov022_022648d4(int index);
extern BOOL Wireless_Send(int channel, void *buffer, int size);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

void func_ov022_02264274(void) {
    u16 packet;

    func_ov022_022648d4(data_ov022_02268e44.unk18c);
    packet = 5;
    Wireless_Send(3, &packet, sizeof(packet));
    Sound_PlayEffect(0x3a, -1, 0, 1);
    data_ov022_02267e44.unk48++;
}
