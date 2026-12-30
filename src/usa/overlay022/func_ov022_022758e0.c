#include "../game/ov022_shared.h"
#include "../game/shared_scene.h"
#include "../game/main_shared.h"

extern BOOL Wireless_IsConnected(void);
extern int Wireless_GetActivity(void);
extern int func_02007e1c(void);
extern BOOL Wireless_HasActivity(void);
extern void Wireless_SetActivity(int value);

int func_ov022_022758e0(void) {
    Ov022_02267e44 *scene = &data_ov022_0227ed84;
    int i;
    int j;

    if (Wireless_IsConnected()) {
        switch (Wireless_GetActivity()) {
        case 4:
            scene->unk40 = 1;
            scene->unk48 = 0x11;
            break;
        case 5:
            scene->unk40 = 1;
            scene->unk48 = 0x14;
            break;
        case 3:
            for (i = 0; i < 2; i++) {
                scene->unk11c4[i] = data_020934c0[i].unk4;
                for (j = 0; j < (u32)data_020934c0[i].unk4; j++) {
                    scene->unk11CC[i][j].id = data_020934c0[i].unkAC[j];
                }
            }
            scene->unk40 = 3;
            scene->unk48 = 0xf;
            break;
        case 1:
            func_02007e1c();
            scene->unk40 = 1;
            scene->unk48 = 4;
            break;
        case 2:
            func_02007e1c();
            scene->unk40 = 1;
            if (gSharedState.duelResult == 0) {
                scene->unk48 = 7;
            } else {
                scene->unk48 = 4;
            }
            break;
        case 0:
        default:
            scene->unk40 = 1;
            scene->unk48 = 4;
            break;
        }
    } else if (Wireless_HasActivity()) {
        switch (Wireless_GetActivity()) {
        case 1:
        case 2:
            func_02007e1c();
            break;
        }
        scene->unk40 = 0;
        scene->unk48 = 0;
        Wireless_SetActivity(0);
    } else {
        scene->unk40 = 0;
        scene->unk48 = 1;
    }
    scene->unk44 = scene->unk40 == 0;
    return 1;
}
