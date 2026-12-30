typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

#define REG_BLDCNT (*(volatile u16 *)0x04000050)
#define REG_DB_BLDCNT (*(volatile u16 *)0x04001050)

typedef struct {
    char pad0[0x898];
    signed char unk898;
} Ov016Work;

typedef struct {
    char pad0[0x30];
    int unk30;
} SharedState;

typedef struct {
    char pad0[0x488];
    u32 unk488_0 : 2;
    u32 unk488_2 : 4;
    u32 unk488_6 : 26;
} UnkStruct_02019a88;

extern Ov016Work data_ov016_02269080;
extern SharedState gSharedState;
extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);
extern int func_ov016_02261cac(void);
extern UnkStruct_02019a88 *func_02019a88(void);
extern void func_020062a8(int);
extern void func_020074b8(void);
extern void VBlank_ClearCallback(void);
extern void func_ov000_021c3658(int arg0);
extern void func_ov000_021c1c90(int value);

int func_ov016_0225e320(void) {
    G2x_SetPlaneBrightness(&REG_BLDCNT, 0x3f, -16);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0x3f, -16);
    if (data_ov016_02269080.unk898 != 2 && data_ov016_02269080.unk898 != 3 && gSharedState.unk30 < 10) {
        gSharedState.unk30 = func_ov016_02261cac();
    }
    if (gSharedState.unk30 == 10 || gSharedState.unk30 == 11 || gSharedState.unk30 == 20) {
        func_02019a88()->unk488_2 = 15;
    } else {
        func_02019a88()->unk488_2 = func_ov016_02261cac();
    }
    func_020062a8(1);
    func_020062a8(2);
    func_020074b8();
    VBlank_ClearCallback();
    func_ov000_021c3658(0);
    func_ov000_021c1c90(1);
    return 1;
}
