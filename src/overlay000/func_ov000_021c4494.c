typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

#define REG_SWAP_BUFFERS (*(volatile u32 *)0x4000540)
#define REG_BG3OFS (*(volatile u32 *)0x400001c)
#define REG_DB_BG3OFS (*(volatile u32 *)0x400101c)
#define REG_BLDCNT ((volatile u16 *)0x4000050)
#define REG_DB_BLDCNT ((volatile u16 *)0x4001050)

typedef struct CellAnimation CellAnimation;

typedef struct {
    int unk0;
    int unk4;
    char pad8[8];
    CellAnimation *unk10;
    char pad14[0x84];
} Unk_021c7a10;

typedef struct {
    int unk0;
} Unk_021c7654;

typedef struct {
    char pad0[0xa];
    u16 unka;
    u32 unkc_0 : 8;
    int unkc_8 : 18;
    int unkc_26 : 4;
} UnkScrollBar;

typedef struct {
    char pad0[0x40];
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    char pad54[8];
    int unk5c;
    char pad60[0x3c0];
    UnkScrollBar unk420;
    char pad430[4];
    Unk_021c7a10 unk434;
    Unk_021c7a10 unk4cc;
    char pad564[0x10];
    Unk_021c7654 unk574;
} Struct_ov000_0225dcc4;

typedef struct {
    char pad0[0x42];
    u16 unk42;
} Unk02094c60;

typedef struct {
    char pad0[4];
    u32 unk4_0 : 3;
} Struct_02096fa8;

extern Struct_ov000_0225dcc4 data_ov000_0225dcc4;
extern Unk02094c60 data_02094c60;
extern Struct_02096fa8 data_02096fa8;

extern void func_ov000_021c4c28(void);
extern void func_ov000_021c7654(Unk_021c7654 *arg0, int x, int y, int unused);
extern void func_ov000_021c6338(void);
extern void func_ov000_021c4ae4(void);
extern void func_ov000_021c4924(void);
extern void func_ov000_021c7a10(Unk_021c7a10 *arg0, void *arg1, int x, int y, int arg4, int frame);
extern int func_ov000_021b6cbc(UnkScrollBar *scrollBar);
extern void SpriteList_Send(int);
extern void SpriteList_Clear(int);
extern void NNS_G3dGlbFlushP(void);
extern void NNS_G3dGeFlushBuffer(void);
extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);

int func_ov000_021c4494(void) {
    Struct_ov000_0225dcc4 *state = &data_ov000_0225dcc4;
    int mode;

    state->unk50 = 0;
    if (state->unk44 > 0) {
        state->unk44--;
    }
    func_ov000_021c4c28();
    func_ov000_021c7654(&state->unk574, 0x80, 0x60, state->unk4c);
    func_ov000_021c6338();
    func_ov000_021c4ae4();
    func_ov000_021c4924();
    if (state->unk420.unka > state->unk420.unkc_0) {
        func_ov000_021c7a10(&state->unk4cc, (void *)2, 0xe3, (state->unk420.unkc_26 == 1) + 0x27, 1, 0);
        func_ov000_021c7a10(&state->unk4cc, (void *)2, 0xe3, func_ov000_021b6cbc(&state->unk420), 1,
                            (state->unk420.unkc_26 == 3) * 2 + 1);
        func_ov000_021c7a10(&state->unk4cc, (void *)2, 0xe3, (state->unk420.unkc_26 == 5) + 0x8b, 1, 2);
    }
    switch (state->unk5c) {
    case 0:
    case 3:
        mode = 0;
        break;
    case 1:
        mode = 1;
        break;
    case 2:
        mode = 2;
        break;
    }
    func_ov000_021c7a10(&state->unk4cc, (void *)2, 0xd, 0x26, 1, mode + 0x14);
    func_ov000_021c7a10(&state->unk4cc, (void *)2, mode * 0x38 + 0x34, 0xaa, 1, mode + 4);
    if (data_02094c60.unk42 & 0x200) {
        func_ov000_021c7a10(&state->unk4cc, (void *)2, 0, 0xa7, 1, 7);
    }
    if (data_02094c60.unk42 & 0x100) {
        func_ov000_021c7a10(&state->unk4cc, (void *)2, 0xd8, 0xa7, 1, 8);
    }
    if (state->unk5c != 3) {
        if ((state->unk4c & 0x10) == 0) {
            func_ov000_021c7a10(&state->unk4cc, (void *)2, 0x22, 0x78, 1, 0x18);
        }
        func_ov000_021c7a10(&state->unk4cc, (void *)2, 0x20, 0x48, 2, 0x19);
        func_ov000_021c7a10(&state->unk4cc, (void *)2, 0x20, 0x58, 2, 0x1a);
    }
    func_ov000_021c7a10(&state->unk434, (void *)1, 0x64, 8, 1, 0);
    func_ov000_021c7a10(&state->unk434, (void *)1, 0, 0x28, 1, 1);
    switch (state->unk40) {
    case 0:
        break;
    case 1:
    case 2:
        if (data_02096fa8.unk4_0 == 5) {
            func_ov000_021c7a10(&state->unk434, (void *)1, 0x10, 0x28, 1, 1);
        }
        break;
    case 3:
    case 4:
        if (data_02096fa8.unk4_0 == 4) {
            func_ov000_021c7a10(&state->unk434, (void *)1, 0x10, 0x28, 1, 1);
        } else if (data_02096fa8.unk4_0 == 5) {
            func_ov000_021c7a10(&state->unk434, (void *)1, 0x24, 0x28, 1, 1);
        }
        break;
    }
    SpriteList_Send(1);
    SpriteList_Send(2);
    SpriteList_Clear(1);
    SpriteList_Clear(2);
    NNS_G3dGlbFlushP();
    NNS_G3dGeFlushBuffer();
    REG_SWAP_BUFFERS = 0;
    G2x_SetPlaneBrightness(REG_BLDCNT, 0x3f, -state->unk44);
    G2x_SetPlaneBrightness(REG_DB_BLDCNT, 0x3f, -state->unk44);
    REG_BG3OFS = (state->unk4c / 4) & 0x1ff;
    REG_DB_BG3OFS = (state->unk4c++ / 4) & 0x1ff;
    return state->unk48;
}
