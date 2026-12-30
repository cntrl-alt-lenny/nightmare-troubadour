typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Script Script;

typedef struct {
    char pad0[0x84];
    void *unk84;
    char pad88[4];
    void *unk8C;
} Object3d;

typedef struct {
    void *file;
    void *animationFiles[3];
    void *unk10;
    void *unk14;
    void *unk18;
    void *unk1C;
    Object3d *object;
    short source;
    u16 borrowed : 1;
} ScriptModelResources;

typedef struct {
    char pad0[0x90];
    ScriptModelResources resources;
} ScriptModel;

typedef struct {
    const char *archive;
    int unk4;
    const char *unk8;
    int unkC;
    const char *unk10;
} ScriptModelData;

typedef struct {
    u32 unk0[23];
} MountedArchive;

extern const char data_020699f8[];
extern const char data_020699fc[];

extern void func_02006d70(void *arg0);
extern Script *Script_GetCurrent(void);
extern void *Script_FindObject(Script *script, int type, int index);
extern void *func_0200ecd4(const char *path);
extern int Archive_MountImage(MountedArchive *archive, const char *name, void *file);
extern int func_0200eaf4(void *block);
extern int sprintf(char *dst, const char *fmt, ...);
extern void *func_02034048(const char *path);
extern void *func_0200e2e8(void *file);
extern int func_0200a928(Object3d *object, int mode, u32 val, int flag);
extern int func_0200e8c4(void *block);
extern void *func_0200e024(void *file);
extern int func_0200a750(Object3d *object, u32 mode, u32 val, int flag);
extern int Archive_Unmount(void *self);

int func_02021cbc(ScriptModel *model, int slot, u32 flags, const ScriptModelData *data) {
    ScriptModelResources *resources = &model->resources;
    MountedArchive archive;
    char name[0x20];
    void *file;

    slot = (signed char)slot;
    if (slot >= 0 && resources->animationFiles[slot] != 0) {
        func_02006d70(resources->animationFiles[slot]);
        resources->animationFiles[slot] = 0;
    }
    if (resources->borrowed) {
        ScriptModel *source = Script_FindObject(Script_GetCurrent(), 3, resources->source);

        file = source->resources.animationFiles[slot];
        resources->animationFiles[slot] = file;
    } else if (slot < 0) {
        file = resources->file;
    } else {
        file = func_0200ecd4(data->archive);
        resources->animationFiles[slot] = file;
    }
    if (Archive_MountImage(&archive, data_020699f8, file) == 0) {
        return 0;
    }
    if ((flags & 1) && (resources->object->unk84 == 0 || !(flags & 0x80))) {
        if (resources->object->unk84 != 0) {
            func_0200eaf4(resources->object->unk84);
            resources->object->unk84 = 0;
        }
        if (data->unk8 != 0) {
            void *animation;

            sprintf(name, data_020699fc, data->unk8);
            animation = func_02034048(name);
            resources->object->unk84 = func_0200e2e8(animation);
            resources->unk10 = animation;
            func_0200a928(resources->object, 0, 0, 1);
            func_0200a928(resources->object, 1, 0, 1);
        }
    }
    if ((flags & 4) && (resources->object->unk8C == 0 || !(flags & 0x80))) {
        if (resources->object->unk8C != 0) {
            func_0200e8c4(resources->object->unk8C);
            resources->object->unk8C = 0;
        }
        if (data->unk10 != 0) {
            void *animation;

            sprintf(name, data_020699fc, data->unk10);
            animation = func_02034048(name);
            resources->object->unk8C = func_0200e024(animation);
            resources->unk18 = animation;
            func_0200a750(resources->object, 0, 0, 1);
            func_0200a750(resources->object, 1, 0, 1);
        }
    }
    Archive_Unmount(&archive);
    return 1;
}
