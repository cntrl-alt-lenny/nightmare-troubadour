#include "game/ov022_shared.h"
#include "game/shared_scene.h"
#include "game/scene2d.h"

typedef struct {
    u32 hour;
    u32 minute;
    u32 second;
} RTCTime;

extern Ov022_02267e44Part2B40 data_ov022_0226a984;
extern Main_02094d80 data_02094d80[2];
extern SceneStep data_02117c78;

extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);
extern void GXx_SetMasterBrightness_(unsigned short *reg, int brightness);
extern void func_020062a8(int engine);
extern void func_02005be4(void);
extern void func_02026f24(void);
extern void func_02027bd4(void);
extern void func_020074b8(void);
extern BOOL Wireless_HasActivity(void);
extern int RTC_GetTime(void *time);
extern BOOL Wireless_IsParent(void);
extern int Wireless_GetActivity(void);
extern void Scene_SetFunction(SceneStep scene);
extern void func_02006c74(int overlay, int secondOverlay, SceneStep start);
extern int func_020119d4(void);
extern int func_ov022_0225e2c0(void);
extern int func_02009240(void);
extern int func_ov022_0225fb58(void);

int func_ov022_0225e320(void) {
    Ov022_02267e44 *scene = &data_ov022_02267e44;
    RTCTime time;
    int i;
    int j;

    G2x_SetPlaneBrightness(&REG_BLDCNT, 0x3f, -16);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0x3f, -16);
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, 0);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, 0);
    func_ov022_0225f554(&data_ov022_0226a984);
    func_020062a8(1);
    func_020062a8(2);
    func_02005be4();
    func_02026f24();
    func_02027bd4();
    func_020074b8();

    gSharedState.choice = 0;
    switch (scene->unk44) {
    case 4:
        if (Wireless_HasActivity()) {
            RTC_GetTime(&time);
            if (time.hour < 2) {
                gSharedState.fieldBackground = 13;
            } else if (time.hour < 5) {
                gSharedState.fieldBackground = 3;
            } else if (time.hour < 12) {
                gSharedState.fieldBackground = 0;
            } else if (time.hour < 17) {
                gSharedState.fieldBackground = 1;
            } else if (time.hour < 19) {
                gSharedState.fieldBackground = 2;
            } else {
                gSharedState.fieldBackground = 3;
            }
            if (gSharedState.fieldBackground != 13 && (gSharedState.random & 1)) {
                gSharedState.fieldBackground += 5;
            }
            if (Wireless_IsParent()) {
                gSharedState.player = 0;
                gSharedState.controls[0] = 0;
                gSharedState.controls[1] = 2;
            } else {
                gSharedState.player = 1;
                gSharedState.controls[0] = 2;
                gSharedState.controls[1] = 0;
            }
            gSharedState.duelists[0] = 0;
            gSharedState.duelists[1] = 0;
            gSharedState.firstPlayer = 2;
            if (Wireless_GetActivity() == 2) {
                gSharedState.duelType = 1;
            } else {
                gSharedState.duelType = 0;
            }
            gSharedState.opponentLevel = 0;
            Scene_SetFunction(func_020119d4);
            return 0;
        }
        break;
    case 5:
        Scene_SetFunction(func_020119d4);
        return 0;
    case 7:
        func_02006c74(0, 14, func_ov022_0225e2c0);
        return 0;
    case 6: {
        /* The inner declaration emits a separate literal for the callback in case 6. */
        extern int func_ov022_0225e2c0(void);

        for (i = 0; i < 2; i++) {
            data_02094d80[i].unk4 = scene->unk11c4[i];
            /* The count is compared as unsigned. A signed comparison changes the branch. */
            for (j = 0; j < (u32)data_02094d80[i].unk4; j++) {
                data_02094d80[i].unkAC[j] = scene->unk11CC[i][j].id;
            }
        }
        func_02006c74(10, 14, func_ov022_0225e2c0);
        return 0;
    }
    case 8:
        gSharedState.choice = 1;
        break;
    }
    Scene_SetFunction(func_02009240);
    data_02117c78 = func_ov022_0225fb58;
    return 0;
}
