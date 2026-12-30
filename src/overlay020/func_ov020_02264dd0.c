typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
} Ov020Banner;

struct Mtx22 {
    int m[4];
};

struct SoundEntry;

typedef struct Unk_02283560 Unk_02283560;

#define REG_DISPCNT (*(volatile u32 *)0x04000000)
#define REG_BG3CNT (*(volatile u16 *)0x0400000e)
#define REG_BG2OFS (*(volatile u32 *)0x04000018)
#define REG_BG3OFS (*(volatile u32 *)0x0400001c)
#define REG_BLDCNT (*(volatile u16 *)0x04000050)
#define REG_DB_DISPCNT (*(volatile u32 *)0x04001000)
#define REG_DB_BG2CNT (*(volatile u16 *)0x0400100c)
#define REG_DB_BLDCNT (*(volatile u16 *)0x04001050)

#define PLANE_BG2 4
#define PLANE_BG3 8
#define PICTURE_PLANES (PLANE_BG2 | PLANE_BG3)
#define OTHER_PLANES 0x33
#define ALL_PLANES 0x3f

extern u32 data_ov020_02282b5c[];
extern u32 data_ov020_02282b4c[];
extern Unk_02283560 data_ov020_02283560;

extern void func_020420c8(int *matrix, int x, int y);
extern void G2x_SetBGyAffine_(void *reg, const struct Mtx22 *mtx, int centerX, int centerY, int scrollX, int scrollY);
extern void G2x_SetPlaneBrightness(volatile u16 *reg, int planes, int brightness);
extern void G2x_SetBlendAlpha_(volatile unsigned short *reg, int planes1, int planes2, int weight1, int weight2);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern void func_ov020_0226e934(Unk_02283560 *arg0, int arg1);

#define SET_LAYER(reg, y) G2x_SetBGyAffine_((reg), &matrix, 0x80, 0x18, 0, (y))
#define SET_OFFSET(reg, y) ((reg) = ((y) << 16) & 0x1ff0000)
#define SHOW_PLANES(reg, planes) { \
    u32 visible = ((reg) & 0x1f00) >> 8; \
    (reg) = ((reg) & ~0x1f00) | ((visible | (planes)) << 8); \
}
#define HIDE_PLANES(reg, planes) { \
    u32 visible = ((reg) & 0x1f00) >> 8; \
    (reg) = ((reg) & ~0x1f00) | ((visible & ~(planes)) << 8); \
}

void func_ov020_02264dd0(Ov020Banner *banner) {
    struct Mtx22 matrix;
    int frame;

    ++banner->unk8;
    func_020420c8(matrix.m, 0x1000, 0x1000);
    frame = banner->unk8;
    if (frame <= 1) {
        SET_LAYER(data_ov020_02282b5c, 192);
    } else if (frame < 8) {
        int done = frame * 2;
        int left = 16 - done;
        int mainY = (done * 72 - left * 48) / 16;
        int subY = (left * 192 + done * 68) / 16;

        SET_OFFSET(REG_BG2OFS, -mainY);
        SET_LAYER(data_ov020_02282b5c, -subY);
        SHOW_PLANES(REG_DISPCNT, PLANE_BG2);
        SHOW_PLANES(REG_DB_DISPCNT, PLANE_BG3);
    } else if (frame < 40) {
        int brightness;

        SET_OFFSET(REG_BG2OFS, -72);
        SHOW_PLANES(REG_DISPCNT, PLANE_BG2);
        SET_LAYER(data_ov020_02282b5c, -68);
        SHOW_PLANES(REG_DB_DISPCNT, PLANE_BG3);
        brightness = (frame - 8) / 2 - 16;
        G2x_SetPlaneBrightness(&REG_BLDCNT, OTHER_PLANES, brightness);
        G2x_SetPlaneBrightness(&REG_DB_BLDCNT, OTHER_PLANES, brightness);
    } else if (frame <= 56) {
        int done;
        int left;
        int lowerY;
        int upperY;
        int mainY;
        int subY;

        if (frame == 56) {
            Sound_PlayEffect(0x44, -1, 0, 1);
        }
        done = (banner->unk8 - 40) * 2;
        left = 32 - done;
        lowerY = (done * 96 + left * 324) / 32;
        upperY = (done * 48 + left * -188) / 32;
        mainY = (done * 48 + left * 72) / 32;
        subY = (done * 96 + left * 68) / 32;

        SET_OFFSET(REG_BG2OFS, -mainY);
        if (upperY + 256 < 192) {
            REG_BG3CNT = (REG_BG3CNT & 0x43) | 0x780;
            SET_OFFSET(REG_BG3OFS, -(upperY + 256));
        } else if (lowerY < 216) {
            REG_BG3CNT = (REG_BG3CNT & 0x43) | 0xf84;
            SET_OFFSET(REG_BG3OFS, -lowerY);
        } else {
            SET_OFFSET(REG_BG3OFS, -192);
        }
        if (lowerY - 256 >= -56) {
            REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x4318;
            SET_LAYER(data_ov020_02282b4c, -(lowerY - 256));
        } else if (upperY >= -48) {
            REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x4210;
            SET_LAYER(data_ov020_02282b4c, -upperY);
        } else {
            SET_LAYER(data_ov020_02282b4c, -192);
        }
        SET_LAYER(data_ov020_02282b5c, -subY);
        SHOW_PLANES(REG_DISPCNT, PICTURE_PLANES);
        SHOW_PLANES(REG_DB_DISPCNT, PICTURE_PLANES);
        REG_BLDCNT = 0;
        REG_DB_BLDCNT = 0;
    } else if (frame < 88) {
        int brightness = 16 - (frame - 56);

        if (brightness < 0) {
            return;
        }
        G2x_SetPlaneBrightness(&REG_BLDCNT, PICTURE_PLANES, brightness);
        G2x_SetPlaneBrightness(&REG_DB_BLDCNT, PICTURE_PLANES, brightness);
    } else if (frame < 104) {
        int done = frame - 88;
        int left = 16 - done;

        G2x_SetBlendAlpha_(&REG_BLDCNT, PICTURE_PLANES, ALL_PLANES, left, done);
        G2x_SetBlendAlpha_(&REG_DB_BLDCNT, PICTURE_PLANES, ALL_PLANES, left, done);
    } else {
        HIDE_PLANES(REG_DISPCNT, PICTURE_PLANES);
        HIDE_PLANES(REG_DB_DISPCNT, PICTURE_PLANES);
        REG_BLDCNT = 0;
        REG_DB_BLDCNT = 0;
        banner->unk0 = 0;
        func_ov020_0226e934(&data_ov020_02283560, 1);
    }
}
