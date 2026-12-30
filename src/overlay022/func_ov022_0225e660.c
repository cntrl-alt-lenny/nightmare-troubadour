typedef unsigned short u16;
typedef unsigned int u32;

typedef void (*SceneStep)(void);

typedef struct {
    int unk0;
    char pad4[0x3c];
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
} UnkOv022_02267e44;

extern UnkOv022_02267e44 data_ov022_02267e44;

extern int func_ov022_0225e630(void);
extern int func_ov022_02265aac(void);
extern int func_ov022_022618f8(void);
extern int func_ov022_02262ed4(void);
extern int func_ov022_022642d8(void);
extern int func_ov022_02266bd4(void);
extern void Wireless_Close(void);
extern int func_ov022_0225fb60(void);
extern int func_ov022_02262158(void);
extern int func_ov022_02263504(void);
extern int func_ov022_02265730(void);
extern void SpriteList_Send(int engine);
extern void SpriteList_Clear(int engine);
extern void NNS_G3dGlbFlushP(void);
extern void NNS_G3dGeFlushBuffer(void);
extern void G2x_SetBlendAlpha_(volatile unsigned short *reg, int planes1, int planes2, int weight1, int weight2);
extern void GXx_SetMasterBrightness_(unsigned short *reg, int brightness);
extern int func_020091c8(void);
extern void Scene_SetFunction(SceneStep scene);
extern int func_0201e4f8(void);

int func_ov022_0225e660(void) {
    UnkOv022_02267e44 *scene = &data_ov022_02267e44;

    scene->unk50 = 0;
    if (scene->unk40 != scene->unk44) {
        scene->unk4c++;
        if (scene->unk4c > 0x10) {
            scene->unk4c = 0x10;
            switch (scene->unk44) {
            case 0:
                func_ov022_0225e630();
                break;
            case 1:
                func_ov022_0225e630();
                break;
            case 2:
                func_ov022_0225e630();
                break;
            case 3:
                func_ov022_02265aac();
                break;
            }
            scene->unk44 = scene->unk40;
            switch (scene->unk44) {
            case 0:
                func_ov022_022618f8();
                break;
            case 1:
                func_ov022_02262ed4();
                break;
            case 2:
                func_ov022_022642d8();
                break;
            case 3:
                func_ov022_02266bd4();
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
        if (func_ov022_0225fb60() != 0) {
            return 1;
        }
        break;
    case 1:
        if (func_ov022_02262158() != 0) {
            return 1;
        }
        break;
    case 2:
        if (func_ov022_02263504() != 0) {
            return 1;
        }
        break;
    case 3:
        if (func_ov022_02265730() != 0) {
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
    *(volatile u32 *)0x4000540 = 0;
    G2x_SetBlendAlpha_((volatile u16 *)0x4000050, 1, 0x3f, 0x10, 0);
    GXx_SetMasterBrightness_((u16 *)0x400006c, -scene->unk4c);
    GXx_SetMasterBrightness_((u16 *)0x400106c, -scene->unk4c);
    if (func_020091c8() != 0) {
        Scene_SetFunction((SceneStep)func_0201e4f8);
        return 0;
    }
    return 0;
}
