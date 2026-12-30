typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef long long s64;

typedef struct {
    float x;
    float y;
    float z;
} Vec3f;

typedef struct {
    Vec3f unk0;
    Vec3f unkc;
} UnkOv016Camera;

typedef struct {
    char pad0[0x898];
    int unk898_0 : 8;
    u32 unk898_8 : 12;
    u32 unk898_20 : 8;
    u32 unk898_28 : 4;
} Ov016Work;

typedef struct {
    char pad0[0xf0];
    int unkf0;
    char padf4[4];
} Ov016Record;

#define F32_TO_FX32(x) (func_0205f840(func_0205f904(4096.0f, (x))))
#define FX_DEG_TO_IDX(deg) ((u16)(((s64)(deg) * 0xb60b60b60bLL + 0x80000000000LL) >> 44))

extern Ov016Work data_ov016_02269080;
extern Ov016Record data_ov016_02262f4c[];
extern UnkOv016Camera data_ov016_02262f1c[];
extern float func_0205f904(float a, float b);
extern float func_0205faf0(float a, float b);
extern int func_0205f840(float x);
extern void func_ov000_021b8b20(int, int, int);
extern void func_ov000_021b85d0(int, int, int);
extern void func_ov000_021b861c(int arg0, int arg1, int arg2);
extern void func_ov000_021b8c0c(int value);

void func_ov016_022614b0(void) {
    int index = data_ov016_02269080.unk898_0;
    Ov016Record *record = &data_ov016_02262f4c[index];

    func_ov000_021b8b20(0, 0xa000, 0x10000);
    if (index <= 1) {
        UnkOv016Camera *camera = &data_ov016_02262f1c[index];
        int x;
        int y;
        int z;

        func_ov000_021b85d0(F32_TO_FX32(camera->unk0.x), F32_TO_FX32(camera->unk0.y), F32_TO_FX32(camera->unk0.z));
        x = F32_TO_FX32(camera->unkc.x);
        y = F32_TO_FX32(func_0205faf0(0.0f, camera->unkc.y));
        z = F32_TO_FX32(camera->unkc.z);
        func_ov000_021b861c((s16)FX_DEG_TO_IDX(x), (s16)FX_DEG_TO_IDX(y), (s16)FX_DEG_TO_IDX(z));
    }
    func_ov000_021b8c0c(record->unkf0);
}
