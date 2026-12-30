typedef unsigned short u16;
typedef unsigned int u32;

#define REG_BLDCNT ((volatile u16 *)0x04000050)
#define REG_MASTER_BRIGHT ((u16 *)0x0400006c)
#define REG_SWAP_BUFFERS (*(volatile u32 *)0x04000540)
#define REG_DB_DISPCNT (*(volatile u32 *)0x04001000)
#define REG_DB_BG2OFS (*(volatile u32 *)0x04001018)
#define REG_DB_MASTER_BRIGHT ((u16 *)0x0400106c)

struct SoundEntry;

typedef struct {
    char pad0[0x2c];
    void *unk2c;
} CellAnimation;

typedef struct {
    int unk0;
    int unk4;
    char pad8[8];
    CellAnimation *unk10[32];
    void *unk90;
    void *unk94;
} Unk_0225fb84;

typedef struct {
    int unk0;
    void *unk4;
    void *unk8;
    void *unkC[3];
} Unk_0225f8ec;

typedef struct {
    char pad0[0x3c];
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    Unk_0225fb84 unk50;
    Unk_0225fb84 unkE8;
    char pad180[0x10];
    Unk_0225f8ec unk190;
} Unk_0225ff24;

typedef struct {
    char pad0[0x44];
    u16 unk44;
    u16 unk46;
} Unk02094c60;

typedef struct {
    int unk0;
    u32 unk4_0 : 3;
    u32 unk4_3 : 1;
    u32 unk4_4 : 28;
} Struct_02096fa8;

extern Unk_0225ff24 data_ov019_0225ff24;
extern Unk02094c60 data_02094c60;
extern Struct_02096fa8 data_02096fa8;

extern unsigned int Touch_IsHeld(void);
extern int func_02006590(void);
extern void Touch_GetPoint(int *x, int *y);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern void func_ov019_0225f8ec(Unk_0225f8ec *arg0, int unused2, int unused3, int unused4);
extern void CellAnimation_SetFrame(CellAnimation *sprite, u16 frame);
extern void func_ov019_0225fb84(Unk_0225fb84 *arg0, void *arg1, int x, int y, int arg4, int arg5);
extern void func_ov019_0225fbf8(Unk_0225fb84 *arg0, void *arg1, int x, int y, int arg4, int frame);
extern void NNS_G2dTickCellAnimation(CellAnimation *animation, int step);
extern void SpriteList_Send(int);
extern void SpriteList_Clear(int);
extern void NNS_G3dGlbFlushP(void);
extern void NNS_G3dGeFlushBuffer(void);
extern void G2x_SetBlendAlpha_(volatile unsigned short *reg, int planes1, int planes2, int weight1, int weight2);
extern void GXx_SetMasterBrightness_(unsigned short *reg, int brightness);
extern void func_ov019_0225f770(void);

int func_ov019_0225e410(void)
{
    Unk_0225ff24 *state = &data_ov019_0225ff24;
    int cancel = 0;
    int x;
    int y;
    int i;

    state->unk44 = 0;
    if (state->unk40 > 0) {
        state->unk40--;
    }
    if (state->unk4C == 0) {
        if (Touch_IsHeld() || func_02006590()) {
            Touch_GetPoint(&x, &y);
            if (x >= 0x20 && x < 0xd8) {
                int offset = y - 0x40;

                if (offset >= 0) {
                    int row = offset / 32;

                    if (row < 3) {
                        if (offset % 32 < 0x18) {
                            if (state->unk48 != row) {
                                state->unk48 = row;
                                Sound_PlayEffect(0x38, -1, 0, 1);
                            }
                            if (func_02006590()) {
                                Sound_PlayEffect(0x3a, -1, 0, 1);
                                state->unk4C = 1;
                            }
                        } else {
                            state->unk44 = 1;
                        }
                    }
                }
            }
            if (x >= 0xe0 && x < 0xf8 && y >= 8 && y < 0x20) {
                cancel = 1;
                state->unk44 = 1;
                if (func_02006590()) {
                    state->unk48 = -1;
                    state->unk4C = 1;
                    Sound_PlayEffect(0x42, -1, 0, 1);
                }
            }
        } else if (data_02094c60.unk46 & 0x40) {
            state->unk48 = (state->unk48 + 2) % 3;
            Sound_PlayEffect(0x38, -1, 0, 1);
        } else if (data_02094c60.unk46 & 0x80) {
            state->unk48 = (state->unk48 + 1) % 3;
            Sound_PlayEffect(0x38, -1, 0, 1);
        } else if (data_02094c60.unk44 & 1) {
            state->unk4C = 1;
            Sound_PlayEffect(0x3a, -1, 0, 1);
        } else if (data_02094c60.unk44 & 2) {
            cancel = 1;
            state->unk48 = -1;
            state->unk4C = 0x14;
            Sound_PlayEffect(0x42, -1, 0, 1);
        }
    }

    func_ov019_0225f8ec(&state->unk190, 0x80, 0x60, state->unk3C);
    if (state->unk48 != 0) {
        CellAnimation_SetFrame(state->unk50.unk10[0], 0);
    }
    func_ov019_0225fb84(&state->unk50, (void *)2, 0x24, 0x44, 0, state->unk48 == 0 && state->unk4C != 0 ? 1 : 0);
    if (state->unk48 != 1) {
        CellAnimation_SetFrame(state->unk50.unk10[4], 0);
    }
    func_ov019_0225fb84(&state->unk50, (void *)2, 0x24, 0x64, 0, (state->unk48 == 1 && state->unk4C != 0 ? 1 : 0) + 4);
    if (state->unk48 != 2) {
        CellAnimation_SetFrame(state->unk50.unk10[6], 0);
    }
    func_ov019_0225fb84(&state->unk50, (void *)2, 0x24, 0x84, 0, (state->unk48 == 2 && state->unk4C != 0 ? 1 : 0) + 6);
    if (state->unk48 == -1 && state->unk4C != 0) {
        cancel = 1;
    }
    func_ov019_0225fbf8(&state->unk50, (void *)2, 0x63, 8, 0, 0x1e);
    func_ov019_0225fbf8(&state->unk50, (void *)2, 0xe0, cancel + 8, 0, cancel + 0x1f);
    CellAnimation_SetFrame(state->unkE8.unk10[0], data_02096fa8.unk4_0 - 1);
    func_ov019_0225fb84(&state->unkE8, (void *)2, 0, 0, 0, 0);
    for (i = 0; i < 8; i++) {
        NNS_G2dTickCellAnimation(state->unk50.unk10[i], 0x1000);
    }
    if (state->unk4C != 0) {
        state->unk4C++;
    }
    if (state->unk44 == 0 && !(state->unk4C & 4) && state->unk48 >= 0) {
        REG_DB_BG2OFS = (((-0x40 - state->unk48 * 32) << 16) & 0x1ff0000) | 0x1e0;
        {
            u32 planes = (REG_DB_DISPCNT & 0x1f00) >> 8;

            REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | ((planes | 4) << 8);
        }
    } else {
        u32 planes = (REG_DB_DISPCNT & 0x1f00) >> 8;

        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | ((planes & ~4) << 8);
    }
    SpriteList_Send(1);
    SpriteList_Send(2);
    SpriteList_Clear(1);
    SpriteList_Clear(2);
    NNS_G3dGlbFlushP();
    NNS_G3dGeFlushBuffer();
    REG_SWAP_BUFFERS = 2;
    G2x_SetBlendAlpha_(REG_BLDCNT, 1, 0x3f, 0x10, 0);
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, -state->unk40);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, -state->unk40);
    func_ov019_0225f770();
    return state->unk4C > 0x1e ? 1 : 0;
}
