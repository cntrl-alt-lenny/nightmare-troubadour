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
    void *animationFiles[7];
    Object3d *object;
    short source;
    u16 borrowed : 1;
} ScriptModelResources;

typedef struct {
    char pad0[0x90];
    ScriptModelResources resources;
} ScriptModel;

extern Script *Script_GetCurrent(void);
extern void *Script_FindObject(Script *script, int type, int index);
extern int func_0200eaf4(void *block);
extern int func_0200e8c4(void *block);
extern void func_02006d70(void *arg0);

int func_02021bc4(ScriptModel *model, int slot, u32 flags) {
    ScriptModelResources *resources = &model->resources;
    void *file;

    slot = (signed char)slot;
    if (resources->borrowed) {
        ScriptModel *source = Script_FindObject(Script_GetCurrent(), 3, resources->source);

        file = source->resources.animationFiles[slot];
    } else if (slot >= 0) {
        file = resources->animationFiles[slot];
    } else {
        file = resources->file;
    }
    if (file == 0) {
        return 1;
    }
    if ((flags & 1) && resources->object->unk84 != 0) {
        func_0200eaf4(resources->object->unk84);
        resources->object->unk84 = 0;
    }
    if ((flags & 4) && resources->object->unk8C != 0) {
        func_0200e8c4(resources->object->unk8C);
        resources->object->unk8C = 0;
    }
    if (!resources->borrowed && slot >= 0 && resources->animationFiles[slot] != 0) {
        func_02006d70(resources->animationFiles[slot]);
        resources->animationFiles[slot] = 0;
    }
    return 1;
}
