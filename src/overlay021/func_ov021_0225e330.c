typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

#define REG_DISPCNT (*(volatile u32 *)0x04000000)
#define REG_BG1OFS (*(volatile u32 *)0x04000014)
#define REG_BG2OFS (*(volatile u32 *)0x04000018)
#define REG_BG3OFS (*(volatile u32 *)0x0400001c)
#define REG_BLDCNT (*(volatile u16 *)0x04000050)
#define REG_DB_DISPCNT (*(volatile u32 *)0x04001000)
#define REG_DB_BG0OFS (*(volatile u32 *)0x04001010)
#define REG_DB_BG1OFS (*(volatile u32 *)0x04001014)
#define REG_DB_BG2OFS (*(volatile u32 *)0x04001018)
#define REG_DB_BG3OFS (*(volatile u32 *)0x0400101c)
#define REG_DB_BLDCNT (*(volatile u16 *)0x04001050)

typedef struct {
    char pad0[0x18];
    void *unk18;
    void *unk1c;
} Unk_021c7b80;

typedef struct {
    void *unk0;
    void *unk4;
    void *unk8;
    char padc[0x58];
} Unk_ov021_0225f894;

typedef struct {
    char pad0[0xc10];
    int unkC10;
    char padC14[8];
    int unkC1C;
} SharedState;

typedef struct {
    char pad0[0x54];
    int unk54;
} Unk_ov021_022622e0;

extern Unk_021c7b80 data_ov021_02262474;
extern Unk_021c7b80 data_ov021_02262494;
extern Unk_021c7b80 data_ov021_022624b4;
extern Unk_ov021_0225f894 data_ov021_022623ac;
extern Unk_ov021_0225f894 data_ov021_02262410;
extern SharedState gSharedState;
extern Unk_ov021_022622e0 data_ov021_022622e0;

extern void func_ov021_02262028(Unk_021c7b80 *arg0);
extern void func_ov021_0225f894(Unk_ov021_0225f894 *arg0);
extern void func_020062a8(int);
extern void func_02005be4(void);
extern void func_02027bd4(void);
extern void func_020074b8(void);
extern void GX_SetGraphicsMode(u32 displayMode, u32 bgMode, u32 bg0Is3d);
extern void GXS_SetGraphicsMode(unsigned int v);
extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);
extern void Scene_SetFunction(void (*callback)(void));
extern int func_020119d4(void);

int func_ov021_0225e330(void) {
    func_ov021_02262028(&data_ov021_02262474);
    func_ov021_02262028(&data_ov021_02262494);
    func_ov021_02262028(&data_ov021_022624b4);
    func_ov021_0225f894(&data_ov021_022623ac);
    func_ov021_0225f894(&data_ov021_02262410);
    func_020062a8(1);
    func_020062a8(2);
    func_02005be4();
    func_02027bd4();
    func_020074b8();
    REG_DISPCNT &= ~0x1f00;
    REG_DB_DISPCNT &= ~0x1f00;
    GX_SetGraphicsMode(1, 0, 1);
    GXS_SetGraphicsMode(0);
    REG_BG1OFS = 0;
    REG_BG2OFS = 0;
    REG_BG3OFS = 0;
    REG_DB_BG0OFS = 0;
    REG_DB_BG1OFS = 0;
    REG_DB_BG2OFS = 0;
    REG_DB_BG3OFS = 0;
    G2x_SetPlaneBrightness(&REG_BLDCNT, 0x3f, -16);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0x3f, -16);
    gSharedState.unkC1C = gSharedState.unkC10 ^ data_ov021_022622e0.unk54;
    Scene_SetFunction((void (*)(void))func_020119d4);
    return 1;
}
