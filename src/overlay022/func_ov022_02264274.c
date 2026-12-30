#include "game/ov022_shared.h"

struct SoundEntry;

extern Ov022_02267e44 data_ov022_02267e44;
extern Ov022_02268e44 data_ov022_02268e44;

extern void func_ov022_022648d4(int index);
extern BOOL Wireless_Send(int channel, void *buffer, int size);

void func_ov022_02264274(void) {
    u16 packet;

    func_ov022_022648d4(data_ov022_02268e44.unk18c);
    packet = 5;
    Wireless_Send(3, &packet, sizeof(packet));
    Sound_PlayEffect(0x3a, -1, 0, 1);
    data_ov022_02267e44.unk48++;
}
