typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int mode;
    int unk4;
    int step;
} Ov020Banner;

typedef struct {
    int unk0;
    u32 version : 3;
    u32 unk4_3 : 1;
    u32 unk4_4 : 28;
} Struct_02096fa8;

struct Mtx22 {
    int m[4];
};

#define REG_DISPCNT_SUB (*(volatile u32 *)0x04001000)
#define REG_BLDCNT_SUB (*(volatile u16 *)0x04001050)

extern Struct_02096fa8 data_02096fa8;
extern u32 data_ov020_02282b4c[];
extern u32 data_ov020_02282b5c[];

extern void func_020420c8(int *matrix, int x, int y);
extern void G2x_SetBlendAlpha_(volatile unsigned short *reg, int planes1, int planes2, int weight1, int weight2);
extern void G2x_SetBGyAffine_(void *regAddress, const struct Mtx22 *mtx, int centerX, int centerY, int scrollX, int scrollY);

void func_ov020_022643b0(Ov020Banner *banner) {
    struct Mtx22 bg2Matrix, bg3Matrix;
    int x, y;
    u32 planes;

    x = data_02096fa8.unk4_3 ? -24 : 24;
    y = 72;
    banner->step++;
    planes = ((REG_DISPCNT_SUB & 0x1f00) >> 8) & ~12;
    if (banner->step < 8) {
        int scale = 0x1000 + ((8 - banner->step) << 12) / 8;

        func_020420c8(bg2Matrix.m, 0x1000, 0x1000);
        func_020420c8(bg3Matrix.m, scale, scale);
        G2x_SetBlendAlpha_(&REG_BLDCNT_SUB, 8, 63, banner->step * 2, 16 - banner->step * 2);
        REG_DISPCNT_SUB = (REG_DISPCNT_SUB & ~0x1f00) | ((planes | 8) << 8);
    } else if (banner->step < 16) {
        func_020420c8(bg2Matrix.m, 0x1000, 0x1000);
        func_020420c8(bg3Matrix.m, 0x1000, 0x1000);
        REG_BLDCNT_SUB = 0;
        REG_DISPCNT_SUB = (REG_DISPCNT_SUB & ~0x1f00) | ((planes | 8) << 8);
    } else if (banner->step < 32) {
        int elapsed;

        func_020420c8(bg2Matrix.m, 0x1000, 0x1000);
        func_020420c8(bg3Matrix.m, 0x1000, 0x1000);
        elapsed = banner->step - 16;
        G2x_SetBlendAlpha_(&REG_BLDCNT_SUB, 4, 63, elapsed, 16 - elapsed);
        REG_DISPCNT_SUB = (REG_DISPCNT_SUB & ~0x1f00) | ((planes | 12) << 8);
    } else if (banner->step < 40) {
        func_020420c8(bg2Matrix.m, 0x1000, 0x1000);
        func_020420c8(bg3Matrix.m, 0x1000, 0x1000);
        REG_BLDCNT_SUB = 0;
        REG_DISPCNT_SUB = (REG_DISPCNT_SUB & ~0x1f00) | ((planes | 4) << 8);
    } else if (banner->step < 48) {
        int scale = ((banner->step - 40) << 12) / 8;
        int left;

        func_020420c8(bg2Matrix.m, 0x1000 + scale, 0x1000 + scale);
        func_020420c8(bg3Matrix.m, 0x1000, 0x1000);
        left = 16 - (banner->step - 40) * 2;
        G2x_SetBlendAlpha_(&REG_BLDCNT_SUB, 4, 63, left, 16 - left);
        REG_DISPCNT_SUB = (REG_DISPCNT_SUB & ~0x1f00) | ((planes | 4) << 8);
    } else {
        func_020420c8(bg2Matrix.m, 0x1000, 0x1000);
        func_020420c8(bg3Matrix.m, 0x1000, 0x1000);
        REG_DISPCNT_SUB = (REG_DISPCNT_SUB & ~0x1f00) | (planes << 8);
        banner->mode = 0;
    }
    G2x_SetBGyAffine_(data_ov020_02282b4c, &bg2Matrix, 128, 16, -x, -y);
    G2x_SetBGyAffine_(data_ov020_02282b5c, &bg3Matrix, 128, 16, -x, -y);
}
