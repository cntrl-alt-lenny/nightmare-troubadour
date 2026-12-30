typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define REG_DB_BG2OFS (*(volatile u32 *)0x04001018)
#define REG_DB_BG3OFS (*(volatile u32 *)0x0400101c)
#define REG_MASTER_BRIGHT ((u16 *)0x0400006c)
#define REG_DB_MASTER_BRIGHT ((u16 *)0x0400106c)
#define REG_SWAP_BUFFERS (*(volatile u32 *)0x04000540)

struct SoundEntry;
typedef struct Unk021b8dec Unk021b8dec;
typedef struct CellAnimation CellAnimation;

typedef struct {
    int x, y, z;
} Vec;

typedef struct {
    int x;
    int y;
} Vec2;

typedef struct {
    int unk0[5];
} Table5;

typedef struct {
    int unk0[8];
} Table8;

typedef struct {
    char pad0[0x54];
} RenderObj;

typedef struct {
    void *unk0;
    int unk4;
} Unk184;

typedef struct {
    RenderObj unk0[3];
    char padfc[0xc];
    Unk021b8dec *unk108[6];
    char pad120[0x20];
    void *unk140[4];
    int unk150[4];
    CellAnimation *unk160[4];
    char pad170[0x14];
    Unk184 unk184[4];
    int unk1a4;
    u32 unk1a8_0 : 1;
    u32 unk1a8_1 : 4;
    u32 unk1a8_5 : 1;
    u32 unk1a8_6 : 9;
    u32 unk1a8_15 : 8;
    u32 unk1a8_23 : 9;
    u32 unk1ac : 8;
    u32 unk1ad : 8;
    u32 unk1ac_16 : 1;
    u32 unk1ac_17 : 1;
    u32 unk1ac_18 : 1;
    u32 unk1ac_19 : 1;
    u32 unk1ac_20 : 4;
    int unk1b0;
    u32 unk1b4;
} UnkStruct_ov014_022601e0;

typedef struct {
    char pad0[0x2c];
    u32 unk2c;
    char pad30[0xb34];
    int unkb64;
    int unkb68;
} Struct_02094160;

typedef struct {
    char pad0[0x44];
    u16 unk44;
} Unk02094c60;

extern UnkStruct_ov014_022601e0 data_ov014_022601e0;
extern Struct_02094160 gSharedState;
extern Unk02094c60 data_02094c60;
extern Vec2 data_ov014_0225fca4[];
extern char *data_ov014_0225fd40[];
extern Table5 data_ov014_0225fd94;
extern Table5 data_ov014_0225fd80;
extern Table8 data_ov014_02260014;
extern Vec data_ov014_0225fd60;

extern int Ov000_IsFadeOver(void);
extern void func_0202d7fc(int a, int b, int c, int d);
extern int func_ov000_021b8c68(Unk021b8dec *obj);
extern void Ov000_AddBrightPlanes(int screen, int planes);
extern void Ov000_SetBrightness(int screen, int brightness);
extern void GXx_SetMasterBrightness_(unsigned short *reg, int brightness);
extern void Ov000_ShowPlanes(int screen, int planes);
extern void Ov000_HidePlanes(int screen, int planes);
extern unsigned int Touch_IsPressed(void);
extern void func_ov000_021b7c9c(int screen, int first, int second);
extern void func_ov000_021b7ce8(int screen, int first, int second);
extern void func_ov000_021b7c58(int screen, int first, int second);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern void func_0201bc9c(void *arg0, CellAnimation **arg1, Unk184 *arg2);
extern void func_0201bb2c(void **arg0, int *arg1, void *arg2, int arg3, int arg4, int arg5, char **arg6, int arg7, int arg8, void *arg9);
extern void func_ov014_0225ec78(int arg0);
extern void Ov000_FadeOut(int white, int frames);
extern void Runtime_SetRandomSeed(u32 seed);
extern int func_0202e214(int, int);
extern void CellAnimation_SetFrame(CellAnimation *sprite, u16 frame);
extern void CellAnimation_SetActive(CellAnimation *sprite, int active);
extern u32 CellAnimation_GetFrame(CellAnimation *sprite);
extern void NNS_G2dTickCellAnimation(CellAnimation *animation, int step);
extern int func_ov014_0225f25c(void);
extern void func_ov014_0225f048(int arg0, int arg1, int arg2, int arg3);
extern void func_ov000_021b81f4(void);
extern void func_ov000_021b8c98(Unk021b8dec *obj, u32 value);
extern void func_ov000_021b8c80(Unk021b8dec *obj, u32 value);
extern void func_ov000_021b8cec(Unk021b8dec *obj);
extern void func_02037754(Vec *scale);
extern void func_0203777c(Vec *position);
extern void NNS_G3dGlbFlushP(void);
extern void func_0203a024(RenderObj *obj);
extern void NNS_G3dGeFlushBuffer(void);
extern void SpriteList_Send(int list);
extern void SpriteList_Clear(int list);
extern void Ov000_UpdateScreens(void);

int func_ov014_0225e3ec(void)
{
    int k;
    int j;
    UnkStruct_ov014_022601e0 *work = &data_ov014_022601e0;
    int done = 0;
    int frame = 0;
    int state;
    int x;
    int unk17;
    int unk18;
    int planes;
    int i;
    int skip;
    int offset;

    offset = -(work->unk1a4 >> 12) & 0x1ff;
    REG_DB_BG2OFS = offset;
    REG_DB_BG3OFS = offset;
    work->unk1a4 += 0x800;
    work->unk1a4 %= 0x100000;
    state = work->unk1ad;
    switch (state) {
    case 0:
        if (Ov000_IsFadeOver()) {
            gSharedState.unkb68 = gSharedState.unkb64;
            gSharedState.unkb64 = 0;
            func_0202d7fc(0, 1, 0, -1);
            state = 10;
        }
        break;
    case 10:
        if (func_ov000_021b8c68(work->unk108[0]) == 0x11c000) {
            Ov000_AddBrightPlanes(0, 1);
            Ov000_SetBrightness(0, 0);
            state++;
        }
        break;
    case 11: {
        int count = (u8)(work->unk1ac + 1);
        int brightness;

        if (count <= 30) {
            brightness = count * 16 / 30;
            GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, brightness);
            GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, brightness);
        } else if (count < 158) {
            Ov000_ShowPlanes(0, 2);
            brightness = 16 - (count - 30) * 16 / 128;
            GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, brightness);
            GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, brightness);
            work->unk1ac_16 = 1;
            work->unk1ac_17 = 1;
            if (count > 60 && ((data_02094c60.unk44 & 9) || Touch_IsPressed())) {
                func_ov000_021b7c9c(1, 0x3f, 0x3f);
                func_ov000_021b7ce8(1, 0, 15);
                func_ov000_021b7c58(1, 16, 0);
                Sound_PlayEffect(0x3a, -1, 0, 1);
                work->unk1ac_18 = 1;
                count = 0;
                work->unk1ac_19 = 1;
                state = 14;
                work->unk1b4 = brightness;
            }
        } else {
            state++;
        }
        work->unk1ac = count;
        break;
    }
    case 12:
        work->unk1ac_18 = 1;
        state++;
        break;
    case 13:
        if ((data_02094c60.unk44 & 9) || Touch_IsPressed()) {
            work->unk1ac = 0;
            func_ov000_021b7c9c(1, 0x3f, 0x3f);
            func_ov000_021b7ce8(1, 0, 15);
            func_ov000_021b7c58(1, 16, 0);
            Sound_PlayEffect(0x3a, -1, 0, 1);
            state++;
        }
        break;
    case 14: {
        int count = work->unk1ac;

        if (count + 1 < 16) {
            func_ov000_021b7c58(1, 16, (count + 1) * 16 / 15);
            if (work->unk1ac_19) {
                int brightness = work->unk1b4 * (15 - (count + 1)) / 15;

                GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, brightness);
                GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, brightness);
            }
        } else if (count + 1 < 48) {
            int weight = (count + 1 - 16) * 16 / 31;

            func_ov000_021b7c58(1, 16 - weight, 16);
        } else if (count + 1 == 48) {
            func_0201bc9c(work->unk140[3], &work->unk160[3], &work->unk184[3]);
            i = 3;
            func_0201bb2c(&work->unk140[i], &work->unk150[i], &work->unk160[i], data_ov014_0225fca4[i].x, data_ov014_0225fca4[i].y, 2, data_ov014_0225fd40, 1, 0x200, &work->unk184[i]);
            state++;
        }
        work->unk1ac = count + 1;
        break;
    }
    case 15: {
        int count = work->unk1ac;

        if (count < 255) {
            count++;
        }
        if (count < 80) {
            int weight = (count - 48) * 16 / 31;

            func_ov000_021b7c58(1, weight, 16 - weight);
        }
        work->unk1ac = count;
        func_ov014_0225ec78(0);
        if (work->unk1a8_5) {
            func_ov000_021b7c58(1, 16, 0);
            work->unk1ac = 32;
            state = 20;
        }
        break;
    }
    case 20:
        func_ov014_0225ec78(1);
        if (work->unk1ac == 0) {
            Ov000_FadeOut(0, 16);
            Runtime_SetRandomSeed(gSharedState.unk2c);
            work->unk1ad = 20;
            func_0202e214(0x8f00000, 16);
            state++;
        }
        work->unk1ac--;
        break;
    case 21:
        func_ov014_0225ec78(1);
        if (Ov000_IsFadeOver()) {
            done = 1;
        }
        break;
    }
    work->unk1ad = state;

    skip = 0;
    unk17 = work->unk1ac_17;
    unk18 = work->unk1ac_18;
    if (unk18) {
        Table5 times = data_ov014_0225fd94;
        Table5 positions = data_ov014_0225fd80;
        int index = work->unk1ac_20;
        int time = work->unk1b0;
        CellAnimation *sprite = work->unk160[0];

        if (time == times.unk0[index]) {
            index++;
            if (index == 5) {
                index = 1;
            }
            CellAnimation_SetFrame(sprite, 0);
            CellAnimation_SetActive(sprite, 1);
        }
        x = positions.unk0[index];
        time++;
        time %= 1200;
        work->unk1ac_20 = index;
        work->unk1b0 = time;
    }
    for (i = 0; i < 4; i++) {
        CellAnimation *sprite = work->unk160[i];

        switch (i) {
        case 3:
            if (func_ov014_0225f25c()) {
                skip = 1;
            }
            break;
        case 0:
            if (unk18) {
                Table8 frames = data_ov014_02260014;

                frame = frames.unk0[CellAnimation_GetFrame(sprite)];
            } else {
                skip = 1;
            }
            break;
        case 1:
            break;
        }
        if (!skip) {
            NNS_G2dTickCellAnimation(sprite, 0x1000);
        }
    }
    func_ov014_0225f048(unk17, unk18, x, frame);
    planes = work->unk1ad < 14 ? 5 : 4;
    if (frame) {
        Ov000_ShowPlanes(1, planes);
    } else {
        Ov000_HidePlanes(1, 5);
    }
    func_ov000_021b81f4();
    for (j = 0; j < 6; j++) {
        Unk021b8dec *obj = work->unk108[j];

        func_ov000_021b8c98(obj, 1);
        switch (j) {
        case 1:
        case 2:
        case 4:
        case 5:
            func_ov000_021b8c80(obj, 1);
            break;
        }
        func_ov000_021b8cec(obj);
    }
    for (k = 0; k < work->unk1a8_15; k++) {
        int hidden = 0;
        Vec scale = data_ov014_0225fd60;
        Vec position = {0, 0, 0};

        switch (k) {
        case 1:
            if (!frame) {
                hidden = 1;
            }
            break;
        case 0:
            if (frame) {
                hidden = 1;
            }
            break;
        case 2:
            if (work->unk1ac_16) {
                hidden = 1;
            }
            break;
        }
        if (!hidden) {
            func_02037754(&scale);
            func_0203777c(&position);
            NNS_G3dGlbFlushP();
            func_0203a024(&work->unk0[k]);
        }
    }
    NNS_G3dGlbFlushP();
    NNS_G3dGeFlushBuffer();
    REG_SWAP_BUFFERS = 2;
    SpriteList_Send(1);
    SpriteList_Send(2);
    SpriteList_Clear(1);
    SpriteList_Clear(2);
    Ov000_UpdateScreens();
    return done;
}
