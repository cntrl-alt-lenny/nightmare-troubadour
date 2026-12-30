#include "../game/ov022_shared.h"

extern struct SoundEntry *func_0202d528(int sound, int slot, int value, int flags);

struct SoundEntry;

extern BOOL Wireless_Send(int channel, void *buffer, int size);

void func_ov022_0227b568(int value) {
    u16 packet[2];

    data_ov022_0227db84.unk208 = value;
    packet[0] = 0xd;
    packet[1] = value;
    Wireless_Send(6, packet, sizeof(packet));
    func_0202d528(0x38, -1, 0, 1);
}
