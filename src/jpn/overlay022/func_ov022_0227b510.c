#include "../game/ov022_shared.h"

extern struct SoundEntry *func_0202d528(int sound, int slot, int value, int flags);

struct SoundEntry;

extern BOOL Wireless_Send(int channel, void *buffer, int size);

void func_ov022_0227b510(void) {
    u16 packet[2];

    packet[0] = 0xe;
    packet[1] = data_ov022_0227db84.unk208;
    Wireless_Send(6, packet, sizeof(packet));
    data_ov022_0227db84.unk20c = 1;
    func_0202d528(0x3a, -1, 0, 1);
}
