#include "../game/ov022_shared.h"
#include "../game/scene.h"
#include "../game/ov000_core.h"
#include "../game/scene2d.h"

extern int func_ov022_02275650(void);
extern int func_ov022_0227ca44(void);
extern void func_ov022_022788c4(void);
extern void func_ov022_02279ea0(void);
extern void func_ov022_0227b270(void);
extern void func_ov022_0227db4c(void);
extern void Wireless_Close(void);
extern int func_ov022_02276b80(void);
extern int func_ov022_02279124(void);
extern int func_ov022_0227a4d0(void);
extern int func_ov022_0227c6c8(void);
extern void NNS_G3dGlbFlushP(void);
extern void NNS_G3dGeFlushBuffer(void);
extern void G2x_SetBlendAlpha_(volatile unsigned short *reg, int planes1, int planes2, int weight1, int weight2);
extern void GXx_SetMasterBrightness_(unsigned short *reg, int brightness);
extern int func_02009040(void);
extern int func_0201e350(void);

int func_ov022_02275680(void) {
    Ov022_02267e44 *scene = &data_ov022_0227ed84;

    scene->unk50 = 0;
    if (scene->unk40 != scene->unk44) {
        scene->unk4c++;
        if (scene->unk4c > 0x10) {
            scene->unk4c = 0x10;
            switch (scene->unk44) {
            case 0:
                func_ov022_02275650();
                break;
            case 1:
                func_ov022_02275650();
                break;
            case 2:
                func_ov022_02275650();
                break;
            case 3:
                func_ov022_0227ca44();
                break;
            }
            scene->unk44 = scene->unk40;
            switch (scene->unk44) {
            case 0:
                func_ov022_022788c4();
                break;
            case 1:
                func_ov022_02279ea0();
                break;
            case 2:
                func_ov022_0227b270();
                break;
            case 3:
                func_ov022_0227db4c();
                break;
            case 4:
            case 5:
            case 6:
            case 7:
                return 1;
            case 8:
            case 9:
                Wireless_Close();
                return 1;
            }
        }
    } else if (scene->unk4c > 0) {
        scene->unk4c--;
    }

    switch (scene->unk44) {
    case 0:
        if (func_ov022_02276b80() != 0) {
            return 1;
        }
        break;
    case 1:
        if (func_ov022_02279124() != 0) {
            return 1;
        }
        break;
    case 2:
        if (func_ov022_0227a4d0() != 0) {
            return 1;
        }
        break;
    case 3:
        if (func_ov022_0227c6c8() != 0) {
            return 1;
        }
        break;
    }

    scene->unk0++;
    SpriteList_Send(1);
    SpriteList_Send(2);
    SpriteList_Clear(1);
    SpriteList_Clear(2);
    NNS_G3dGlbFlushP();
    NNS_G3dGeFlushBuffer();
    REG_SWAP_BUFFERS = 0;
    G2x_SetBlendAlpha_(&REG_BLDCNT, 1, 0x3f, 0x10, 0);
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, -scene->unk4c);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, -scene->unk4c);
    if (func_02009040() != 0) {
        Scene_SetFunction(func_0201e350);
        return 0;
    }
    return 0;
}
