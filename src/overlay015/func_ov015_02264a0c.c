typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef long long s64;

typedef struct {
    u8 pad0[0x494];
    u32 unk494_0 : 5;
} Ov015State;

typedef struct {
    u8 pad0[0xc];
    float unkC;
    float unk10;
    float unk14;
    u8 pad18[0x18];
} Unk022697c4;

#define F32_TO_FX32(x) (func_0205f840(func_0205f904(4096.0f, (x))))
#define FX_DEG_TO_IDX(deg) ((u16)(((s64)(deg) * 0xb60b60b60bLL + 0x80000000000LL) >> 44))

extern Ov015State data_ov015_0226b4a8;
extern Unk022697c4 data_ov015_022697c4[];

extern float func_0205f904(float a, float b);
extern float func_0205faf0(float a, float b);
extern int func_0205f840(float x);
extern void func_ov000_021b8b20(int, int, int);
extern void func_ov000_021b85d0(int, int, int);
extern void func_ov000_021b861c(int arg0, int arg1, int arg2);

void func_ov015_02264a0c(void) {
    Unk022697c4 *entry = &data_ov015_022697c4[data_ov015_0226b4a8.unk494_0];
    int x;
    int y;
    int z;

    func_ov000_021b8b20(0, 0xa000, 0x10000);
    func_ov000_021b85d0(0, 0xae65, 0);
    x = F32_TO_FX32(entry->unkC);
    y = F32_TO_FX32(func_0205faf0(0.0f, entry->unk10));
    z = F32_TO_FX32(entry->unk14);
    func_ov000_021b861c((s16)FX_DEG_TO_IDX(x), (s16)FX_DEG_TO_IDX(y), (s16)FX_DEG_TO_IDX(z));
}
