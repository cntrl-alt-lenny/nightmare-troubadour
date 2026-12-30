typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

#define REG_BLDCNT (*(volatile u16 *)0x04000050)
#define REG_DB_BLDCNT (*(volatile u16 *)0x04001050)
#define REG_MASTER_BRIGHT ((u16 *)0x0400006c)
#define REG_DB_MASTER_BRIGHT ((u16 *)0x0400106c)
#define REG_POWCNT1 (*(volatile u16 *)0x04000304)

typedef struct {
    u8 pad0[0x1a8];
    u32 unk1a8_0 : 1;
    u32 unk1a8_1 : 4;
    u8 pad1ac[1];
    u8 unk1ad;
} UnkStruct_ov014_022601e0;

typedef struct {
    char pad0[0x30];
    int unk30;
    int unk34;
} Struct_02094160;

extern UnkStruct_ov014_022601e0 data_ov014_022601e0;
extern Struct_02094160 gSharedState;

extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);
extern void GXx_SetMasterBrightness_(unsigned short *reg, int brightness);
extern void func_020062a8(int);
extern void func_020074b8(void);

int func_ov014_0225e320(void)
{
    UnkStruct_ov014_022601e0 *work = &data_ov014_022601e0;

    G2x_SetPlaneBrightness(&REG_BLDCNT, 0x3f, -16);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0x3f, -16);
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, 0);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, 0);
    REG_POWCNT1 &= ~0x8000;
    func_020062a8(1);
    func_020062a8(2);
    func_020074b8();
    if (work->unk1a8_0) {
        gSharedState.unk30 = 1;
        gSharedState.unk34 = work->unk1a8_1;
    } else {
        gSharedState.unk30 = 0;
        gSharedState.unk34 = 0;
    }
    return 1;
}
