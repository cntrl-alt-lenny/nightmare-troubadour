#include "../game/script_objects.h"
#include "../game/file_archives.h"
#include <nnsys/fnd_heap.h>
#include <nitro/mi.h>
#include "../game/main_shared.h"
#include "../game/object3d.h"
extern const char data_02068db8[];
extern const char data_02068dbc[];
extern Script *Script_GetCurrent(void);
extern void *Script_FindObject(Script *script, int type, int index);
extern void *func_0200eb20(const char *path);
extern int sprintf(char *dst, const char *fmt, ...);
extern void *func_02031fec(const char *path);
extern Object3d *func_02022d48(ScriptModel *self);
extern Object3d *func_0200a92c(void *model, Object3d *parent, void *tracks, int mode);
extern Object3d *func_0200aa80(void *model, void *tracks, int mode);
extern int func_0200a120(Object3d *o, u32 mode, int val, int flag);
extern Object3d *func_0200a9a4(void *model, Object3d *parent);
extern Object3d *func_0200ab58(Model *model);
extern void func_02007244(void *block);
extern int func_0200a7a0(Object3d *object, int mode, u32 val, int flag);
extern int func_0200a368(Object3d *o, u32 mode, int val, int flag);
extern int func_0200a5c8(Object3d *object, u32 mode, u32 val, int flag);
extern int Archive_Unmount(void *self);

int func_020221c8(ScriptModel *model, const ScriptModelData *data, int source, int parent) {
    ScriptModelResources *resources;
    ScriptObjectState header;
    MountedArchive archive;
    char name[0x20];
    Model *block;
    void *file;
    int i;

    header = model->state;
    MI_CpuClear32(model, sizeof(*model));
    model->state = header;
    model->data = *data;
    model->pos = data->pos;
    model->rot.x = 0;
    model->rot.y = 0;
    model->rot.z = 0;
    model->scale.x = 0x1000;
    model->scale.y = 0x1000;
    model->scale.z = 0x1000;
    model->alpha.x = 0x1f0;
    model->alpha.y = 0;
    model->alpha.z = 0;
    model->isMesh = 0;
    model->visible = 1;
    model->active = 1;
    model->whiteDiffuse = 1;
    model->lightMask = 15;
    for (i = 0; i < 6; i++) {
        model->motions[i].slot = -1;
        model->motions[i].active = 0;
    }
    resources = &model->resources;
    if (source >= 0) {
        ScriptModel *other = Script_FindObject(Script_GetCurrent(), 3, source);

        resources->file = other->resources.file;
        resources->source = source;
        resources->borrowed = 1;
    } else {
        resources->file = func_0200eb20(data->archive);
        resources->borrowed = 0;
    }
    if (!Archive_MountImage(&archive, data_02068db8, resources->file)) {
        return 0;
    }
    sprintf(name, data_02068dbc, data->unk4);
    resources->animationFiles[2] = func_02031fec(name);
    block = func_0200e1d8(resources->animationFiles[2]);
    if (data->unk14) {
        void *tracks;

        sprintf(name, data_02068dbc, data->unk14);
        file = func_02031fec(name);
        tracks = func_0200d9c4(file);
        resources->animationFiles[6] = file;
        if (parent >= 0) {
            resources->object = func_0200a92c(block, func_02022d48(Script_FindObject(Script_GetCurrent(), 3, parent)), tracks, 1);
        } else {
            resources->object = func_0200aa80(block, tracks, 1);
        }
        func_0200a120(resources->object, 0, 0, 1);
        func_0200a120(resources->object, 1, 0, 1);
    } else if (parent >= 0) {
        resources->object = func_0200a9a4(block, func_02022d48(Script_FindObject(Script_GetCurrent(), 3, parent)));
    } else {
        resources->object = func_0200ab58(block);
    }
    func_02007244(block);
    NNS_FndFreeToExpHeap(data_020956a4.unk2c, block);
    resources->object->unk68_6 = 1;
    resources->object->lightMask = model->lightMask;
    if (data->unk8) {
        sprintf(name, data_02068dbc, data->unk8);
        file = func_02031fec(name);
        resources->object->nodeAnimation = func_0200e134(file);
        resources->animationFiles[3] = file;
        func_0200a7a0(resources->object, 0, 0, 1);
        func_0200a7a0(resources->object, 1, 0, 1);
    }
    if (data->unkc) {
        sprintf(name, data_02068dbc, data->unkc);
        file = func_02031fec(name);
        resources->object->colourTracks = func_0200db8c(file);
        resources->animationFiles[4] = file;
        func_0200a368(resources->object, 0, 0, 1);
        func_0200a368(resources->object, 1, 0, 1);
    }
    if (data->unk10) {
        sprintf(name, data_02068dbc, data->unk10);
        file = func_02031fec(name);
        resources->object->matrixTracks = func_0200de70(file);
        resources->animationFiles[5] = file;
        func_0200a5c8(resources->object, 0, 0, 1);
        func_0200a5c8(resources->object, 1, 0, 1);
    }
    Archive_Unmount(&archive);
    return 1;
}
