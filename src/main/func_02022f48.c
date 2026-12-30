typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int x;
    int y;
    int z;
} Vec3;

typedef struct {
    char pad0[0xb8];
    Vec3 unkB8;
    char padC4[0xc];
    Vec3 unkD0;
    int unkDC;
    char padE0[8];
    Vec3 unkE8;
    char padF4[0x72];
    u16 active : 1;
    u16 unk166_1 : 1;
    u16 unk166_2 : 1;
    u16 unk166_3 : 1;
    u16 unk166_4 : 1;
    u16 unk166_5 : 1;
    u16 unk166_6 : 1;
    u16 unk166_7 : 1;
    u16 unk166_8 : 8;
} ScriptModel;

#define REG_MTX_MODE (*(volatile u32 *)0x04000440)

extern int func_020228b0(ScriptModel *model);
extern int func_02022054(ScriptModel *model);

int func_02022f48(ScriptModel *model) {
    if (model->active) {
        REG_MTX_MODE = 2;
        if (!model->unk166_4) {
            model->unkB8.x <<= 4;
            model->unkB8.y <<= 4;
            model->unkB8.z <<= 4;
            model->unkE8.x <<= 4;
            model->unkE8.y <<= 4;
            model->unkE8.z <<= 4;
            model->unkD0.x <<= 4;
            model->unkD0.y <<= 4;
            model->unkD0.z <<= 4;
        }
        if (model->unk166_2) {
            if (model->unk166_1 && model->unkDC != 0) {
                if (!model->unk166_6 || !model->unk166_7) {
                    func_020228b0(model);
                }
            }
        } else {
            func_02022054(model);
        }
        if (!model->unk166_4) {
            model->unkB8.x >>= 4;
            model->unkB8.y >>= 4;
            model->unkB8.z >>= 4;
            model->unkE8.x >>= 4;
            model->unkE8.y >>= 4;
            model->unkE8.z >>= 4;
            model->unkD0.x >>= 4;
            model->unkD0.y >>= 4;
            model->unkD0.z >>= 4;
        }
    }
    return 1;
}
