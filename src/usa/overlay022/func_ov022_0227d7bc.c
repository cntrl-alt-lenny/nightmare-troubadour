#include "../game/ov022_shared.h"

extern struct SoundEntry *func_0202d568(int sound, int slot, int value, int flags);

struct SoundEntry;

extern BOOL Wireless_Send(int channel, void *buffer, int size);

void func_ov022_0227d7bc(void) {
    u16 packet;

    data_ov022_0227ed84.unk80 = 1;
    data_ov022_0227ed84.unk40 = 6;
    packet = 0xb;
    Wireless_Send(6, &packet, sizeof(packet));
    data_ov022_0227fd84.unk210 = 0;
    func_0202d568(0x3a, -1, 0, 1);
}
