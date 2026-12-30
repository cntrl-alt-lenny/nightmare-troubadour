typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Object3d Object3d;

typedef struct {
    void *file;
    void *animationFiles[2];
    char pad0c[4];
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    Object3d *object;
    u16 unk24;
    u16 borrowed : 1;
    u16 unk26_1 : 15;
} ScriptModelResources;

typedef struct {
    char pad0[0x90];
    ScriptModelResources resources;
} ScriptModel;

extern int func_0200a928(Object3d *object, unsigned int mode, int val, int flag);
extern int func_0200a4f0(Object3d *object, unsigned int mode, int val, int flag);
extern int func_0200a750(Object3d *object, u32 mode, u32 val, int flag);
extern int func_0200a2a8(Object3d *object, unsigned int unk1, int unk2, int unk3);

int func_02021ebc(ScriptModel *model, int mode, u32 flag, u32 val) {
    ScriptModelResources *resources = &model->resources;
    Object3d *object = resources->object;
    int masked = flag & 1;

    switch (mode) {
    case 0:
        if (resources->unk10 != 0) {
            func_0200a928(object, 6, val, masked);
            func_0200a928(object, 1, val, masked);
        }
        if (resources->unk14 != 0) {
            func_0200a4f0(object, 6, val, masked);
            func_0200a4f0(object, 1, val, masked);
        }
        if (resources->unk18 != 0) {
            func_0200a750(object, 6, val, masked);
            func_0200a750(object, 1, val, masked);
        }
        if (resources->unk1c != 0) {
            func_0200a2a8(object, 6, val, masked);
            func_0200a2a8(object, 1, val, masked);
        }
        break;
    case 1:
    case 2:
        if (resources->unk10 != 0) {
            func_0200a928(object, 5, val, masked);
        }
        if (resources->unk14 != 0) {
            func_0200a4f0(object, 5, val, masked);
        }
        if (resources->unk18 != 0) {
            func_0200a750(object, 5, val, masked);
        }
        if (resources->unk1c != 0) {
            func_0200a2a8(object, 5, val, masked);
        }
        break;
    }
    return 1;
}
