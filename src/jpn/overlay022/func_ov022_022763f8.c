#include <runtime/string.h>
#include "../game/ov022_shared.h"
#include "../game/save.h"
#include "../game/shared_scene.h"

extern struct SoundEntry *func_0202d528(int sound, int slot, int value, int flags);

typedef struct {
    int unk0;
    char unk4[2];
    char unk6[2][17];
} GameInfo;

extern char data_020933ea[];
extern char data_02095c55[];
extern u8 data_ov022_0227c8c8[];

extern int Wireless_GetState(void);
extern void Wireless_StartSearch(void);
extern void Wh_SetGameInfo(const void *info, BOOL open);
extern void func_02019d3c(void);

void func_ov022_022763f8(void) {
    GameInfo info;
    Ov022_02267e44 *scene = &data_ov022_0227cb84;

    if (Wireless_GetState() == 3) {
        Wireless_StartSearch();
        scene->unk48 = 1;
    } else {
        info.unk0 = 1;
        gSharedState.nameLanguages[0] = gSave.unk5cc_3;
        info.unk4[0] = gSharedState.nameLanguages[0];
        strcpy(data_020933ea, data_02095c55);
        strcpy(info.unk6[0], data_020933ea);
        {
            char *dst = info.unk6[1];
            const u8 *src = data_ov022_0227c8c8;
            int i;
            for (i = 0; i < 1; i++) {
                *dst++ = *src++;
            }
        }
        Wh_SetGameInfo(&info, 1);
        func_02019d3c();
        scene->unk58 = 0;
        scene->unk60 = 0;
        scene->unk5c = 0;
        scene->unk48 = 2;
    }
    func_0202d528(0x3a, -1, 0, 1);
}
