typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

#define REG_BLDCNT (*(volatile u16 *)0x04000050)
#define REG_DB_BLDCNT (*(volatile u16 *)0x04001050)
#define REG_DB_BG0OFS (*(volatile u32 *)0x04001010)

typedef struct {
    char pad0[0x30];
    int unk30;
} Struct_02094160;

typedef struct {
    char pad0[0x2c4];
    u32 unk2c4_0 : 21;
    u32 unk2c4_21 : 4;
    u32 unk2c4_25 : 7;
} Struct_ov018_022602c0;

extern Struct_02094160 gSharedState;
extern Struct_ov018_022602c0 data_ov018_022602c0;

extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);
extern void func_02026f24(void);
extern void func_02027bd4(void);
extern void func_020062a8(int);
extern void func_020074b8(void);

int func_ov018_0225e320(void)
{
    G2x_SetPlaneBrightness(&REG_BLDCNT, 0x3f, -16);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0x3f, -16);
    func_02026f24();
    func_02027bd4();
    func_020062a8(1);
    func_020062a8(2);
    func_020074b8();
    REG_DB_BG0OFS = 0;
    gSharedState.unk30 = data_ov018_022602c0.unk2c4_21;
    return 1;
}
