typedef unsigned short u16;
typedef unsigned int u32;

typedef struct TextState TextState;
struct SoundEntry;

typedef struct {
    int x, y, z;
} Vec;

typedef struct {
    int unk0;
    int unk4;
} Ov000Obj;

typedef struct {
    int unk0;
    int unk4;
} Unk_0225f3e4;

typedef struct {
    int unk0;
    char pad4[0x48];
    int unk4c;
    char pad50[0x2af0];
    Unk_0225f3e4 unk2b40;
} UnkOv022_02267e44;

typedef struct {
    char pad0[0x14];
    u16 unk14;
} Unk02094e60;

typedef struct {
    char pad0[0xd08];
    int unkd08;
} Struct_02094160;

typedef struct {
    char pad0[0x44];
    u16 unk44;
} Unk02094c60;

typedef struct {
    int unk0;
    u32 unk4 : 3;
} Struct_02096fa8;

typedef struct {
    char pad0[0xfc];
    u32 unkFC;
} State;

#define REG_DISPCNT (*(volatile u32 *)0x04000000)
#define REG_BLDCNT (*(volatile u16 *)0x04000050)
#define REG_MASTER_BRIGHT ((u16 *)0x0400006c)
#define REG_SWAP_BUFFERS (*(volatile u32 *)0x04000540)
#define REG_DB_DISPCNT (*(volatile u32 *)0x04001000)
#define REG_DB_BG2OFS (*(volatile u32 *)0x04001018)
#define REG_DB_BLDCNT (*(volatile u16 *)0x04001050)
#define REG_DB_MASTER_BRIGHT ((u16 *)0x0400106c)

extern UnkOv022_02267e44 data_ov022_02267e44;
extern Unk02094e60 data_02094e60;
extern Struct_02094160 gSharedState;
extern Unk02094c60 data_02094c60;
extern TextState data_02093df0;
extern Struct_02096fa8 data_02096fa8;
extern const short gSinCosTable[];
extern const Vec data_ov022_02267ce0;
extern const Vec data_ov022_02267cd4;
extern int gG3dGlobal_ModelRotation[];
extern State gG3dGlobal;
extern Ov000Obj data_ov022_0226aaa0;

extern unsigned int Touch_IsPressed(void);
extern void func_ov022_02267528(int card);
extern void Text_InitArea(TextState *text, int width, int height);
extern void *Layer_GetTiles(int layer);
extern char *GameText_Get(int id);
extern char *Card_GetName(int id);
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);
extern u16 *Layer_GetMap(int layer);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);
extern void func_02027538(int arg0, int arg1);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern int func_02000b40(void *arg0);
extern void func_ov022_022674e0(void);
extern void func_ov022_0226731c(int arg0);
extern void MTX_Identity33_(int *matrix);
extern void MI_Copy36B(int *src, int *dst);
extern void func_02037754(Vec *scale);
extern void func_0203777c(Vec *position);
extern void NNS_G3dGlbFlushP(void);
extern void func_0203a024(Ov000Obj *obj);
extern void func_ov022_0225f3e4(Unk_0225f3e4 *arg0, int arg1, int x, int y, int arg4, int arg5);
extern void SpriteList_Send(int list);
extern void SpriteList_Clear(int list);
extern void NNS_G3dGeFlushBuffer(void);
extern void G2x_SetBlendAlpha_(volatile unsigned short *reg, int planes1, int planes2, int weight1, int weight2);
extern void GXx_SetMasterBrightness_(unsigned short *reg, int brightness);

int func_ov022_02264e04(void) {
    char text[256];
    int light;
    UnkOv022_02267e44 *scene = &data_ov022_02267e44;
    int count = gSharedState.unkd08;
    int card = data_02094e60.unk14;
    int done = 0;
    int width;

    if (scene->unk4c > 0) {
        scene->unk4c--;
    }
    if (scene->unk0 >= 0x40 && (Touch_IsPressed() || (data_02094c60.unk44 & 1))) {
        u32 planes;

        done = 1;
        planes = (REG_DB_DISPCNT & 0x1f00) >> 8;
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | ((planes & ~2) << 8);
    }
    if (scene->unk0 < 0x20) {
        light = scene->unk0 - 0x14;
        if (light < 0) {
            light = 0;
        }
        func_ov022_02267528(1);
    } else {
        light = 12;
        func_ov022_02267528(data_02094e60.unk14);
    }
    if (scene->unk0 == 0x20) {
        char *tiles;

        Text_InitArea(&data_02093df0, 26, 7);
        tiles = (char *)Layer_GetTiles(6) + 0x20;
        if (data_02096fa8.unk4) {
            char *format = GameText_Get(0xd8);
            char *name = Card_GetName(card);

            OS_SPrintf(text, format, count, name);
        } else {
            char *format = GameText_Get(0xd8);
            char *name = Card_GetName(card);

            OS_SPrintf(text, format, name, count);
        }
        Text_DrawWithOutline(&data_02093df0, text, tiles, 1, 1, 12);
        Text_WriteMap(&data_02093df0, Layer_GetMap(6) + 0x123, 1, 0);
        func_02027538(card, count);
        gSharedState.unkd08 = 0;
        Sound_PlayEffect(0x6a, -1, 0, 1);
    }
    func_02000b40(&data_02093df0);
    func_ov022_022674e0();
    width = scene->unk0 - 0x20;
    if (width < 0) {
        width = -width;
    }
    if (width > 0x20) {
        width = 0x20;
    }
    func_ov022_0226731c(gSinCosTable[((width << 9) >> 4) * 2]);
    {
        Vec scale = data_ov022_02267ce0;
        Vec position = data_ov022_02267cd4;
        int rotation[9];

        MTX_Identity33_(rotation);
        MI_Copy36B(rotation, gG3dGlobal_ModelRotation);
        gG3dGlobal.unkFC &= ~0xa4;
        func_02037754(&scale);
        func_0203777c(&position);
        NNS_G3dGlbFlushP();
        func_0203a024(&data_ov022_0226aaa0);
    }
    if (scene->unk0 > 0x20 && done == 0) {
        func_ov022_0225f3e4(&scene->unk2b40, 2, 0xdc, 0x64, 0, (scene->unk0 & 0x10) ? 0 : 1);
    }
    scene->unk0++;
    SpriteList_Send(1);
    SpriteList_Send(2);
    SpriteList_Clear(1);
    SpriteList_Clear(2);
    NNS_G3dGlbFlushP();
    NNS_G3dGeFlushBuffer();
    REG_SWAP_BUFFERS = 0;
    G2x_SetBlendAlpha_(&REG_BLDCNT, 1, 0x3f, 16, 0);
    REG_DB_BG2OFS = ((12 - light) << 18) & 0x1ff0000;
    G2x_SetBlendAlpha_(&REG_DB_BLDCNT, 4, 0x3f, light, 16 - light);
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, -scene->unk4c);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, -scene->unk4c);
    return done;
}
