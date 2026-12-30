#include <runtime/string.h>
#include "../game/ov022_shared.h"
#include "../game/shared_scene.h"
#include "../game/main_shared.h"

extern struct SoundEntry *func_0202d528(int sound, int slot, int value, int flags);

typedef struct {
    int unk0;
    char unk4[2];
    char unk6[2][17];
} GameInfo;

struct SoundEntry;

extern Main_020974a8 data_02095b88;
extern char data_020933ea[];
extern char data_02093402[];

extern BOOL Wireless_Send(int channel, void *buffer, int size);
extern void Wh_SetGameInfo(const void *info, BOOL open);

void func_ov022_0227633c(void) {
    u16 packet[3];
    GameInfo info;

    packet[0] = 1;
    packet[1] = 1;
    packet[2] = data_02095b88.unkf4;
    Wireless_Send(2, packet, sizeof(packet));
    info.unk0 = 2;
    info.unk4[0] = gSharedState.nameLanguages[0];
    info.unk4[1] = gSharedState.nameLanguages[1];
    strcpy(info.unk6[0], data_020933ea);
    strcpy(info.unk6[1], data_02093402);
    Wh_SetGameInfo(&info, 0);
    data_ov022_0227cb84.unk40 = 1;
    data_ov022_0227cb84.unk48++;
    func_0202d528(0x3a, -1, 0, 1);
}
