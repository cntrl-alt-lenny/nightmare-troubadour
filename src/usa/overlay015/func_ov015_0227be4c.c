typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 unk0[4][3];
} ColorTable;

typedef struct {
    u32 unk0_0 : 4;
    u32 unk0_4 : 4;
    u32 unk0_8 : 3;
    u32 unk0_11 : 8;
    u32 unk0_19 : 13;
    int unk4[3];
    int unk10[3];
} Ov015Light;

extern const ColorTable data_ov015_02280b88;
extern unsigned char func_020189e4(void);
extern void NNS_G3dGlbLightColor(unsigned int a, unsigned int b);
extern void G3d_SetDefaultPolygonAttributes(int lights, int polygonMode, int cull, int polygonId, int alpha, int miscFlags);

int func_ov015_0227be4c(Ov015Light *self, int value) {
    ColorTable colors = data_ov015_02280b88;
    int state = self->unk0_0;
    int next = self->unk0_4;
    int to = (value >> 8) / 64;
    int from = self->unk0_8;

    if (to != from) {
        state = 1;
        next = state;
    }
    switch (state) {
    case 1: {
        int i;

        self->unk0_11 = 0;
        for (i = 0; i < 3; i++) {
            self->unk4[i] = colors.unk0[from][i];
            self->unk10[i] = colors.unk0[to][i] - colors.unk0[from][i];
        }
        self->unk0_8 = to;
        state++;
    }
    case 2: {
        int *base = self->unk4;
        int *delta = self->unk10;
        int ratio = func_020189e4();
        u16 color = (base[0] + delta[0] * ratio / 255) | ((base[1] + delta[1] * ratio / 255) << 5) | ((base[2] + delta[2] * ratio / 255) << 10);

        NNS_G3dGlbLightColor(0, color);
        NNS_G3dGlbLightColor(1, color);
        NNS_G3dGlbLightColor(2, color);
        G3d_SetDefaultPolygonAttributes(7, 0, 2, 0, 0x1f, 0x800);
        self->unk0_11 = ratio;
        break;
    }
    }
    self->unk0_0 = (u8)state;
    self->unk0_4 = (u8)next;
    return 1;
}
