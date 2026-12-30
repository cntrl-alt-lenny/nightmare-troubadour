typedef unsigned char u8;
typedef unsigned int u32;
typedef long long s64;

typedef struct {
    int x, y, z;
} Vec;

typedef struct {
    float x, y, z;
} VecF;

typedef struct {
    VecF unk0;
    VecF unkC;
    VecF unk18;
    VecF unk24;
} Unk022697c4;

typedef struct {
    u8 pad0[0x494];
    u32 unk494_0 : 5;
} Ov015State;

extern Ov015State data_ov015_0226b4a8;
extern Unk022697c4 data_ov015_022697c4[];
extern int Fx_Divide(int numerator, int denominator);
/* The compiler's own float multiply and float to int helpers (_fmul, _ffix);
   called by name because the symbol table has no other name for them. */
extern float func_0205f904(float a, float b);
extern int func_0205f840(float x);

void func_ov015_022648d4(int x, int y, int width, int height, Vec *out, int noMargin) {
    Unk022697c4 *area = &data_ov015_022697c4[data_ov015_0226b4a8.unk494_0];
    VecF *max = &area->unk18;
    int marginX = 0x5000;
    int marginZ = 0x3c00;
    int minX = func_0205f840(func_0205f904(4096.0f, area->unk0.x));
    int minZ = func_0205f840(func_0205f904(4096.0f, area->unk0.z));
    int ratio;
    int size;

    if (noMargin) {
        marginX = marginZ = 0;
    }
    ratio = Fx_Divide(x, width);
    size = func_0205f840(func_0205f904(4096.0f, max->x)) - minX + marginX * 2;
    out->x = minX + (int)(((s64)size * ratio + 0x800) >> 12) - marginX;
    out->y = 0;
    ratio = Fx_Divide(y, height);
    size = func_0205f840(func_0205f904(4096.0f, max->z)) - minZ + marginZ * 2;
    out->z = minZ + (int)(((s64)size * ratio + 0x800) >> 12) - marginZ;
}
