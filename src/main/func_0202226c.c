typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;

typedef struct Object3d Object3d;

typedef struct {
    void *file;
    void *animationFiles[2];
    char pad0c[0x14];
    Object3d *object;
    u16 unk24;
    u16 borrowed : 1;
    u16 unk26_1 : 15;
} ScriptModelResources;

typedef struct {
    char pad0[0xc];
    s16 slot;
    u8 unke;
    u8 active : 1;
    u8 unkf_1 : 7;
} ScriptMotion;

typedef struct {
    char pad0[0x90];
    ScriptModelResources resources;
    char padb8[0x48];
    ScriptMotion motions[6];
    char pad160[6];
    u16 active : 1;
    u16 unk166_1 : 15;
} ScriptModel;

extern int func_0200aa7c(Object3d *object);
extern void func_02006d70(void *arg0);
extern int Script_FreeMotionSlot(int slot);

int func_0202226c(ScriptModel *model) {
    ScriptModelResources *resources = &model->resources;
    int i;

    if (resources->object != 0) {
        func_0200aa7c(resources->object);
        resources->object = 0;
    }
    if (resources->file != 0 && !resources->borrowed) {
        func_02006d70(resources->file);
        resources->file = 0;
    }
    for (i = 0; i < 2; i++) {
        if (resources->animationFiles[i] != 0 && !resources->borrowed) {
            func_02006d70(resources->animationFiles[i]);
            resources->animationFiles[i] = 0;
        }
    }
    for (i = 0; i < 6; i++) {
        if (model->motions[i].slot >= 0) {
            Script_FreeMotionSlot(model->motions[i].slot);
            model->motions[i].slot = -1;
            model->motions[i].active = 0;
        }
    }
    model->active = 0;
    return 1;
}
