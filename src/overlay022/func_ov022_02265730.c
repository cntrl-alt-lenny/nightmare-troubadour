#include "game/ov022_shared.h"

extern Ov022_02267e44 data_ov022_02267e44;
extern Ov022_02268e44 data_ov022_02268e44;

extern BOOL Wireless_IsConnected(void);
extern BOOL Wireless_IsBusy(void);
extern BOOL Wireless_Send(int channel, void *buffer, int size);
extern int func_ov022_022658e4(void);
extern void func_ov022_0226623c(void);
extern void func_ov022_02267260(int arg0);
extern void func_ov022_02266a28(int arg0);
extern void func_ov022_02265ae0(void);

int func_ov022_02265730(void) {
    Ov022_02267e44 *scene = &data_ov022_02267e44;
    u16 packet[9];
    int i;

    data_ov022_02268e44.unk224 = scene->unk84 = -1;
    data_ov022_02268e44.unk220 = scene->unk80 = -1;
    if (!Wireless_IsConnected()) {
        scene->unk40 = 0;
        scene->unk48 = 0;
        scene->unk70 = 0;
    } else if (func_ov022_022658e4() == 0 && !Wireless_IsBusy()) {
        switch (scene->unk48) {
        case 12:
            if (scene->unk120c[0] != 0) {
                scene->unk120c[0]++;
            }
            if (scene->unk120c[1] != 0) {
                scene->unk120c[1]++;
            }
            func_ov022_0226623c();
            if (scene->unk120c[0] > 30 && scene->unk120c[1] > 30) {
                func_ov022_02267260(0);
                func_ov022_02266a28(1);
                scene->unk1214[1] = 0;
                scene->unk1214[0] = scene->unk1214[1];
                scene->unk48++;
            }
            break;
        case 13:
            if (scene->unk1214[0] != 0) {
                scene->unk1214[0]++;
            }
            if (scene->unk1214[1] != 0) {
                scene->unk1214[1]++;
            }
            func_ov022_0226623c();
            break;
        case 15:
            if (scene->unk11c4[0] != 0) {
                packet[0] = 12;
                packet[1] = scene->unk11c4[0];
                for (i = 0; i < scene->unk11c4[0]; i++) {
                    packet[i + 2] = scene->unk11cc[i];
                }
                Wireless_Send(6, packet, sizeof(packet));
            }
            scene->unk48 = 12;
            break;
        }
    }
    func_ov022_02265ae0();
    return 0;
}
