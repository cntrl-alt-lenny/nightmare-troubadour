#include "../game/file_archives.h"
#include "../game/script_objects.h"
extern const char data_02068db8[];
extern const char data_02068dbc[];

extern void func_02006c94(void *arg0);
extern Script *Script_GetCurrent(void);
extern void *Script_FindObject(Script *script, int type, int index);
extern void *func_0200eb20(const char *path);

extern int func_0200e940(void *block);
extern int sprintf(char *dst, const char *fmt, ...);
extern void *func_02031fec(const char *path);
extern int func_0200a7a0(Object3d *object, int mode, u32 val, int flag);
extern int func_0200e710(MatrixTracks *block);
extern int func_0200a5c8(Object3d *object, u32 mode, u32 val, int flag);
extern int Archive_Unmount(void *self);

int func_02021b14(ScriptModel *model, int slot, u32 flags, const ScriptModelData *data) {
    ScriptModelResources *resources = &model->resources;
    MountedArchive archive;
    char name[0x20];
    void *file;

    slot = (signed char)slot;
    if (slot >= 0 && resources->animationFiles[slot] != 0) {
        func_02006c94(resources->animationFiles[slot]);
        resources->animationFiles[slot] = 0;
    }
    if (resources->borrowed) {
        ScriptModel *source = Script_FindObject(Script_GetCurrent(), 3, resources->source);

        file = source->resources.animationFiles[slot];
        resources->animationFiles[slot] = file;
    } else if (slot < 0) {
        file = resources->file;
    } else {
        file = func_0200eb20(data->archive);
        resources->animationFiles[slot] = file;
    }
    if (Archive_MountImage(&archive, data_02068db8, file) == 0) {
        return 0;
    }
    if ((flags & 1) && (resources->object->nodeAnimation == 0 || !(flags & 0x80))) {
        if (resources->object->nodeAnimation != 0) {
            func_0200e940(resources->object->nodeAnimation);
            resources->object->nodeAnimation = 0;
        }
        if (data->unk8 != 0) {
            void *animation;

            sprintf(name, data_02068dbc, data->unk8);
            animation = func_02031fec(name);
            resources->object->nodeAnimation = func_0200e134(animation);
            resources->animationFiles[3] = animation;
            func_0200a7a0(resources->object, 0, 0, 1);
            func_0200a7a0(resources->object, 1, 0, 1);
        }
    }
    if ((flags & 4) && (resources->object->matrixTracks == 0 || !(flags & 0x80))) {
        if (resources->object->matrixTracks != 0) {
            func_0200e710(resources->object->matrixTracks);
            resources->object->matrixTracks = 0;
        }
        if (data->unk10 != 0) {
            void *animation;

            sprintf(name, data_02068dbc, data->unk10);
            animation = func_02031fec(name);
            resources->object->matrixTracks = func_0200de70(animation);
            resources->animationFiles[5] = animation;
            func_0200a5c8(resources->object, 0, 0, 1);
            func_0200a5c8(resources->object, 1, 0, 1);
        }
    }
    Archive_Unmount(&archive);
    return 1;
}
