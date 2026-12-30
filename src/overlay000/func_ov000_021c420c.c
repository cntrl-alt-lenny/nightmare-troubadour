typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

#define REG_SWAP_BUFFERS (*(volatile u32 *)0x4000540)
#define REG_BG3OFS (*(volatile u32 *)0x400001c)
#define REG_DB_BG3OFS (*(volatile u32 *)0x400101c)
#define REG_BLDCNT ((volatile u16 *)0x4000050)
#define REG_DB_BLDCNT ((volatile u16 *)0x4001050)

typedef struct Unk_021c7654 Unk_021c7654;

typedef struct {
    char pad0[0x90];
    void *unk90;
    void *unk94;
} Unk_021c7b80;

typedef struct {
    void *unk0;
    void *unk4;
    void *unk8;
    void *unkC[3];
} Unk_021c798c;

typedef struct {
    char pad0[0x40];
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    char pad50[0x78];
    char unkc8[0x36c];
    Unk_021c7b80 unk434;
    Unk_021c7b80 unk4cc;
    char pad564[0x10];
    Unk_021c798c unk574;
} Struct_ov000_0225dcc4;

typedef struct {
    char pad0[4];
    u32 unk4_0 : 3;
    char pad8[0x5c4];
    u8 unk5cc_0 : 3;
    u8 unk5cc_3 : 3;
} Struct_02096fa8;

typedef struct {
    char pad0[0xbda];
    u8 unkbda;
    u8 unkbdb;
} Struct_02094160;

extern Unk_021c7654 data_ov000_0225e238;
extern Struct_ov000_0225dcc4 data_ov000_0225dcc4;
extern Struct_02096fa8 data_02096fa8;
extern Struct_02094160 gSharedState;
extern char data_02097575[];
extern char data_02094d3c[2][0x18];
extern char data_02094d54[];
extern char data_02097586[];
extern char data_02097591[];

/* Empty parameter list: this caller passes a fourth argument (0 in r3), but
   the definition of func_ov000_021c7654 takes only (arg0, x, y). */
extern void func_ov000_021c7654(Unk_021c7654 *arg0, int x, int y, int unused);
extern void NNS_G3dGlbFlushP(void);
extern void NNS_G3dGeFlushBuffer(void);
extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);
extern void MI_CpuFill8(void *dst, u8 value, u32 size);
extern char *strcpy(char *dst, const char *src);
extern void func_ov000_021c7b80(Unk_021c7b80 *arg0);
extern void func_ov000_021c798c(Unk_021c798c *arg0);
extern void func_020062a8(int arg0);
extern void func_02026f24(void);
extern void func_02027bd4(void);
extern void func_02005be4(void);
extern void func_020074b8(void);

int func_ov000_021c420c(void) {
    Struct_ov000_0225dcc4 *state = &data_ov000_0225dcc4;

    func_ov000_021c7654(&data_ov000_0225e238, 0x80, 0x60, 0);
    NNS_G3dGlbFlushP();
    NNS_G3dGeFlushBuffer();
    REG_SWAP_BUFFERS = 0;
    REG_BG3OFS = (data_ov000_0225dcc4.unk4c / 4) & 0x1ff;
    REG_DB_BG3OFS = (data_ov000_0225dcc4.unk4c++ / 4) & 0x1ff;
    G2x_SetPlaneBrightness(REG_BLDCNT, 0x3f, -data_ov000_0225dcc4.unk44 / 4);
    G2x_SetPlaneBrightness(REG_DB_BLDCNT, 0x3f, -data_ov000_0225dcc4.unk44 / 4);
    if (data_ov000_0225dcc4.unk44 < 0x40) {
        state->unk44++;
        return 0;
    }
    switch (state->unk40) {
    case 0:
        MI_CpuFill8(data_02097575, 0, 0x11);
        strcpy(data_02097575, state->unkc8);
        data_02096fa8.unk5cc_3 = data_02096fa8.unk4_0;
        break;
    case 1:
        MI_CpuFill8(data_02094d3c[0], 0, 0x18);
        strcpy(data_02094d3c[0], state->unkc8);
        gSharedState.unkbda = data_02096fa8.unk4_0;
        break;
    case 2:
        MI_CpuFill8(data_02094d54, 0, 0x18);
        strcpy(data_02094d54, state->unkc8);
        gSharedState.unkbdb = data_02096fa8.unk4_0;
        break;
    case 3:
        MI_CpuFill8(data_02097586, 0, 0xb);
        strcpy(data_02097586, state->unkc8);
        break;
    case 4:
        MI_CpuFill8(data_02097591, 0, 0xb);
        strcpy(data_02097591, state->unkc8);
        break;
    }
    func_ov000_021c7b80(&state->unk434);
    func_ov000_021c7b80(&state->unk4cc);
    func_ov000_021c798c(&state->unk574);
    func_020062a8(1);
    func_020062a8(2);
    func_02026f24();
    func_02027bd4();
    func_02005be4();
    func_020074b8();
    return 1;
}
