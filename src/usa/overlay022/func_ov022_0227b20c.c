#include "../game/ov022_shared.h"

extern struct SoundEntry *func_0202d568(int sound, int slot, int value, int flags);

struct SoundEntry;

extern void func_ov022_0227b86c(int index);
extern BOOL Wireless_Send(int channel, void *buffer, int size);

void func_ov022_0227b20c(void) {
    u16 packet;

    func_ov022_0227b86c(data_ov022_0227fd84.unk18c);
    packet = 5;
    Wireless_Send(3, &packet, sizeof(packet));
    func_0202d568(0x3a, -1, 0, 1);
    data_ov022_0227ed84.unk48++;
}
