#include "game/ov022_shared.h"

struct SoundEntry;

extern int func_ov022_02262ea8(void);
extern BOOL Wireless_Send(int channel, void *buffer, int size);

void func_ov022_02262e28(int choice) {
    Ov022_02267e44 *scene = &data_ov022_02267e44;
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
