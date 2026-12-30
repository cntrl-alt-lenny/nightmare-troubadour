typedef int BOOL;
typedef int s32;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[8];
    int active;
    char padc[4];
    int speed;
} CellAnimation;

typedef struct {
    char pad0[0x64];
} Unk_ov021_0225f894;

typedef struct {
    char pad0[4];
    int step;
    int unk8;
    char padc[0x40];
    int unk4c[2];
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    char pad6c[0x10];
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
    char pad8c[0x40];
    Unk_ov021_0225f894 unkcc[2];
    char pad194[0x10];
    CellAnimation *unk1a4;
} Unk_ov021_022622e0;

typedef struct {
    char pad0[0xc1c];
    int unkc1c;
} Struct_02094160;

typedef struct {
    u16 type;
    u16 value;
} Message;

struct SoundEntry;

#define REG_BG1OFS (*(volatile u32 *)0x04000014)
#define REG_DB_BG1OFS (*(volatile u32 *)0x04001014)
#define REG_BLDCNT ((volatile u16 *)0x04000050)
#define REG_DB_BLDCNT ((volatile u16 *)0x04001050)
#define REG_SWAP_BUFFERS (*(volatile u32 *)0x04000540)

extern Unk_ov021_022622e0 data_ov021_022622e0;
extern Struct_02094160 gSharedState;
extern int data_ov021_022620cc[];

extern int func_ov021_0225ecec(void);
extern void CellAnimation_SetFrame(CellAnimation *sprite, u16 frame);
extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);
extern void NNS_G2dTickCellAnimation(CellAnimation *animation, int step);
extern int CellAnimation_IsPlaying(CellAnimation *sprite);
extern int func_ov021_02260d60(void);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern void func_ov021_0225fd34(int arg0);
extern BOOL Wireless_HasActivity(void);
extern int rand(void);
extern void NNS_GfdResetFrmTexVramState(void);
extern void NNS_GfdResetFrmPlttVramState(void);
extern void func_ov021_0225f788(Unk_ov021_0225f894 *arg0, int arg1);
extern BOOL Wireless_Send(int channel, void *buffer, int size);
extern int func_ov021_022602c8(void);
extern void func_ov021_022604c0(int arg0, int arg1);
extern void func_ov021_0225fae4(void);
extern int func_ov021_0225f8e4(void);
extern void G3d_ResetDrawingState(void);
extern void G3d_ResetMatrixStacks(void);
extern void func_ov021_0225f2b8(void);
extern void func_ov021_02260918(void);
extern void func_ov021_02260754(void);
extern void func_ov021_022612c4(void);
extern void func_ov021_02260fb0(void);
extern void func_ov021_0225fe5c(void);
extern void func_ov021_0225fc90(void);
extern void SpriteList_Send(int engine);
extern void SpriteList_Clear(int engine);
extern void NNS_G3dGlbFlushP(void);
extern void NNS_G3dGeFlushBuffer(void);

static inline void SetStep(int step) {
    data_ov021_022622e0.step = step;
    data_ov021_022622e0.unk8 = 0;
}

static inline void NextStep(void) {
    data_ov021_022622e0.step++;
    data_ov021_022622e0.unk8 = 0;
}

static inline BOOL AdvanceTimer(int *timer, int limit, int speed) {
    *timer += (*timer < limit ? 1 : 0) * speed;
    return *timer >= limit;
}

int func_ov021_0225e488(void) {
    Unk_ov021_022622e0 *work = &data_ov021_022622e0;
    int i;

    work->unk7c = 0;
    if (!func_ov021_0225ecec()) {
        return 1;
    }
    switch (work->step) {
    case 0:
        CellAnimation_SetFrame(work->unk1a4, 0);
        work->unk68 = 0;
        work->unk84 = 0;
        work->unk80 = 0x60;
        work->unk88 = 0x100;
        NextStep();
        break;
    case 1:
        G2x_SetPlaneBrightness(REG_BLDCNT, 2, -(16 - work->unk68 / 16));
        G2x_SetPlaneBrightness(REG_DB_BLDCNT, 0x12, -(16 - work->unk68 / 16));
        if (work->unk68 == 0x100) {
            NextStep();
            *REG_BLDCNT = 0;
            *REG_DB_BLDCNT = 0;
            work->unk1a4->speed = 0x1000;
            work->unk1a4->active = 1;
        }
        break;
    case 2:
        NNS_G2dTickCellAnimation(work->unk1a4, 0x1000);
        if (!CellAnimation_IsPlaying(work->unk1a4)) {
            NextStep();
        }
        break;
    case 3:
        if (AdvanceTimer(&work->unk8, 0x200, 8)) {
            NextStep();
            work->unk1a4->speed = -0x1000;
            work->unk1a4->active = 1;
        }
        break;
    case 4:
        NNS_G2dTickCellAnimation(work->unk1a4, 0x1000);
        if (!CellAnimation_IsPlaying(work->unk1a4)) {
            switch (gSharedState.unkc1c) {
            case 3:
                work->unk58 = 1;
                SetStep(17);
                break;
            case 4:
                work->unk58 = -1;
                SetStep(16);
                break;
            default:
                NextStep();
                break;
            }
        }
        break;
    case 5:
        if (work->unk84 < 0x80) {
            work->unk84 += 8;
        } else {
            NextStep();
        }
        break;
    case 15:
        if (work->unk84 < 0x100) {
            work->unk84 += 8;
        } else {
            work->unk84 = 0;
            *REG_BLDCNT = 0;
            NextStep();
        }
        break;
    case 7:
        if (func_ov021_02260d60()) {
            Sound_PlayEffect(0x3a, -1, 0, 1);
            NextStep();
        }
        break;
    case 6:
        if (AdvanceTimer(&work->unk8, 0x100, 16)) {
            NextStep();
            func_ov021_0225fd34(0);
        }
        break;
    case 17:
        if (AdvanceTimer(&work->unk8, 0x100, 8)) {
            NextStep();
            func_ov021_0225fd34(1);
        }
        break;
    case 9:
        if (work->unk8 == 0) {
            if (Wireless_HasActivity()) {
                if (work->unk5c == 0) {
                    break;
                }
            } else {
                work->unk4c[1] = rand() % 3;
                if (work->unk4c[0] == work->unk4c[1]) {
                    work->unk4c[1] = rand() % 3;
                }
            }
            NNS_GfdResetFrmTexVramState();
            NNS_GfdResetFrmPlttVramState();
            for (i = 0; i < 2; i++) {
                func_ov021_0225f788(&work->unkcc[i], data_ov021_022620cc[work->unk4c[i]]);
            }
            work->unk58 = (work->unk4c[1] - work->unk4c[0] + 7) % 3 - 1;
            work->unk54 = work->unk58 < 0 ? 1 : 0;
        }
        if (AdvanceTimer(&work->unk8, 0x100, 8)) {
            work->unk5c = 0;
            NextStep();
        }
        break;
    case 8:
        if (AdvanceTimer(&work->unk8, 0x100, 8)) {
            if (Wireless_HasActivity()) {
                Message msg;

                msg.type = 0;
                msg.value = work->unk4c[0];
                Wireless_Send(4, &msg, sizeof(msg));
            }
            NextStep();
        }
        break;
    case 10:
    case 11:
    case 13:
    case 19:
    case 20:
        if (AdvanceTimer(&work->unk8, 0x100, 8)) {
            NextStep();
        }
        break;
    case 12:
        if (work->unk8 == 0) {
            Sound_PlayEffect(0x49, -1, 0, 1);
        }
        if (AdvanceTimer(&work->unk8, 0x100, 8)) {
            if (work->unk58 == 0) {
                SetStep(13);
            } else {
                SetStep(15);
            }
        }
        break;
    case 14:
        if (AdvanceTimer(&work->unk8, 0x100, 8)) {
            SetStep(6);
        }
        break;
    case 16:
        if (work->unk58 == -1 && work->unk88 > 0) {
            work->unk88 -= 16;
        } else {
            NextStep();
        }
        break;
    case 18:
        if (func_ov021_022602c8()) {
            func_ov021_022604c0(work->unk54, 1);
            NextStep();
        }
        break;
    case 21:
        if (work->unk8 == 0) {
            if (!Wireless_HasActivity()) {
                work->unk64 = 1;
            } else {
                u16 type = 3;

                Wireless_Send(4, &type, sizeof(type));
            }
        }
        if (AdvanceTimer(&work->unk8, 0x100, 4) && work->unk64 != 0) {
            NextStep();
            func_ov021_0225fae4();
        }
        break;
    case 22:
        work->unk8++;
        if (func_ov021_0225f8e4()) {
            return 1;
        }
        break;
    }
    REG_BG1OFS = (work->unk88 << 16) & 0x1ff0000;
    REG_DB_BG1OFS = (work->unk88 << 16) & 0x1ff0000;
    G3d_ResetDrawingState();
    G3d_ResetMatrixStacks();
    func_ov021_0225f2b8();
    func_ov021_02260918();
    func_ov021_02260754();
    func_ov021_022612c4();
    func_ov021_02260fb0();
    func_ov021_0225fe5c();
    func_ov021_0225fc90();
    SpriteList_Send(1);
    SpriteList_Send(2);
    SpriteList_Clear(1);
    SpriteList_Clear(2);
    NNS_G3dGlbFlushP();
    NNS_G3dGeFlushBuffer();
    REG_SWAP_BUFFERS = 0;
    return 0;
}
