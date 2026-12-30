typedef unsigned short u16;
typedef int s32;

#define REG_MASTER_BRIGHT ((u16 *)0x0400006c)
#define REG_DB_MASTER_BRIGHT ((u16 *)0x0400106c)
#define REG_BLDCNT (*(volatile u16 *)0x04000050)
#define REG_DB_BLDCNT (*(volatile u16 *)0x04001050)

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
    char pad44[4];
    int unk48;
    char pad4C[4];
    Unk_021c7b80 unk50;
    Unk_021c7b80 unkE8;
    char pad180[0x10];
    Unk_021c798c unk190;
} Unk_0225ff24;

typedef struct {
    char pad0[0x30];
    int unk30;
} Struct_02094160;

extern Unk_0225ff24 data_ov019_0225ff24;
extern Struct_02094160 gSharedState;

extern void GXx_SetMasterBrightness_(unsigned short *reg, int brightness);
extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);
extern void func_ov019_0225fb00(Unk_021c798c *arg0);
extern void func_ov019_0225fd68(Unk_021c7b80 *arg0);
extern void func_020062a8(int);
extern void func_02005be4(void);
extern void func_02026f24(void);
extern void func_02027bd4(void);
extern void func_020074b8(void);

int func_ov019_0225e320(void)
{
    Unk_0225ff24 *state = &data_ov019_0225ff24;

    if (state->unk40 < 0x10) {
        state->unk40++;
        GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, -state->unk40);
        GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, -state->unk40);
        return 0;
    }
    G2x_SetPlaneBrightness(&REG_BLDCNT, 0x3f, -16);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0x3f, -16);
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, 0);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, 0);
    gSharedState.unk30 = state->unk48 + 1;
    func_ov019_0225fb00(&state->unk190);
    func_ov019_0225fd68(&state->unk50);
    func_ov019_0225fd68(&state->unkE8);
    func_020062a8(1);
    func_020062a8(2);
    func_02005be4();
    func_02026f24();
    func_02027bd4();
    func_020074b8();
    return 1;
}
