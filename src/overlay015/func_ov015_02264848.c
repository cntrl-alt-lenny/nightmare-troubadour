typedef unsigned char u8;
typedef unsigned int u32;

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
    u32 unk494_5 : 27;
} Ov015State;

extern Ov015State data_ov015_0226b4a8;
extern Unk022697c4 data_ov015_022697c4[];
extern u8 data_ov015_0226b920[];
extern void func_ov015_022648d4(int x, int y, int width, int height, Vec *out, int noMargin);
/* The compiler's own float multiply and float to int helpers (_fmul, _ffix);
   called by name because the symbol table has no other name for them. */
extern float func_0205f904(float a, float b);
extern int func_0205f840(float x);
extern void func_ov000_021b85d0(int x, int y, int z);

void func_ov015_02264848(int x, int y, int width, int height) {
    int index = data_ov015_0226b4a8.unk494_0;
    Unk022697c4 *place = &data_ov015_022697c4[index];
    Vec pos;
    Vec *offset;

    func_ov015_022648d4(x, y, width, height, &pos, 1);
    pos.y = func_0205f840(func_0205f904(4096.0f, place->unk0.y));
    offset = (Vec *)data_ov015_0226b920;
    func_ov000_021b85d0(pos.x + offset->x, pos.y + offset->y, pos.z);
}
