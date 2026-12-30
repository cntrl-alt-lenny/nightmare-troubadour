typedef short s16;
typedef unsigned short u16;
typedef long long s64;

typedef struct {
    float x;
    float y;
    float z;
} Vec3f;

typedef struct {
    Vec3f unk0;
    Vec3f unkc;
} UnkOv015Camera;

#define F32_TO_FX32(x) (func_0205eb54(func_0205ec18(4096.0f, (x))))
#define FX_DEG_TO_IDX(deg) ((u16)(((s64)(deg) * 0xb60b60b60bLL + 0x80000000000LL) >> 44))

extern float data_ov015_02280b38[6];
extern float func_0205ec18(float a, float b);
extern float func_0205ee04(float a, float b);
extern int func_0205eb54(float x);
extern void func_ov000_021b6a74(int, int, int);
extern void func_ov000_021b6524(int, int, int);
extern void func_ov000_021b6570(int arg0, int arg1, int arg2);

void func_ov015_022803d0(void) {
    UnkOv015Camera *camera = (UnkOv015Camera *)data_ov015_02280b38;
    int x;
    int y;
    int z;

    func_ov000_021b6a74(0, 0xa000, 0x10000);
    func_ov000_021b6524(F32_TO_FX32(camera->unk0.x), F32_TO_FX32(camera->unk0.y), F32_TO_FX32(camera->unk0.z));
    x = F32_TO_FX32(camera->unkc.x);
    y = F32_TO_FX32(func_0205ee04(0.0f, camera->unkc.y));
    z = F32_TO_FX32(camera->unkc.z);
    func_ov000_021b6570((s16)FX_DEG_TO_IDX(x), (s16)FX_DEG_TO_IDX(y), (s16)FX_DEG_TO_IDX(z));
}
