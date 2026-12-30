typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

#define REG_DB_BG2OFS (*(volatile u32 *)0x04001018)
#define REG_DB_BLDCNT (*(volatile u16 *)0x04001050)
#define REG_MASTER_BRIGHT ((u16 *)0x0400006c)
#define REG_DB_MASTER_BRIGHT ((u16 *)0x0400106c)
#define REG_BLDCNT (*(volatile u16 *)0x04000050)

typedef struct {
    void *unk0;
    void *unk4;
    void *unk8;
} Unk_ov021_0225f894;

typedef struct {
    char unk0[0x10c];
} UnkOv022_2b40;

typedef struct {
    char pad0[0x4c];
    int unk4c;
    char pad50[0x2af0];
    UnkOv022_2b40 unk2b40;
    Unk_ov021_0225f894 unk2c4c;
} UnkOv022_02267e44;

typedef struct {
    char pad0[0x30];
    int unk30;
} Struct_02094160;

extern UnkOv022_02267e44 data_ov022_02267e44;
extern Struct_02094160 gSharedState;

extern void G2x_SetBlendAlpha_(volatile unsigned short *reg, int planes1, int planes2, int weight1, int weight2);
extern void GXx_SetMasterBrightness_(unsigned short *reg, int brightness);
extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);
extern int func_02007ef8(void);
extern int func_02020990(void);
extern void func_ov022_0225f554(UnkOv022_2b40 *arg0);
extern void func_ov022_0225f320(Unk_ov021_0225f894 *arg0);
extern void func_020062a8(int);
extern void func_02005be4(void);
extern void func_02026f24(void);
extern void func_02027bd4(void);
extern void func_020074b8(void);

int func_ov022_02264cc0(void) {
    UnkOv022_02267e44 *scene = &data_ov022_02267e44;
    int left;

    scene->unk4c++;
    left = 12 - (scene->unk4c < 12 ? scene->unk4c : 12);
    REG_DB_BG2OFS = ((12 - left) << 18) & 0x1ff0000;
    G2x_SetBlendAlpha_(&REG_DB_BLDCNT, 4, 0x3f, left, 16 - left);
    if (scene->unk4c < 16) {
        GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, -scene->unk4c);
        GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, -scene->unk4c);
        return 0;
    }
    G2x_SetPlaneBrightness(&REG_BLDCNT, 0x3f, -16);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0x3f, -16);
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, 0);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, 0);
    if (gSharedState.unk30 == 0x32) {
        func_02007ef8();
    }
    func_02020990();
    func_ov022_0225f554(&scene->unk2b40);
    func_ov022_0225f320(&scene->unk2c4c);
    func_020062a8(1);
    func_020062a8(2);
    func_02005be4();
    func_02026f24();
    func_02027bd4();
    func_020074b8();
    return 1;
}
