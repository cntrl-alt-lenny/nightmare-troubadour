#include "game/memory_clear.h"
#include "game/object3d.h"
#include "game/ov000_object.h"

typedef struct Script Script;
typedef struct NarcHeader NarcHeader;
typedef struct NarcBlock NarcBlock;

typedef struct {
    char pad0[0x50];
    NarcHeader *file;
    NarcBlock *fat;
    char *image;
} Archive;

typedef struct {
    char pad0[0x2c];
    char *unk2c;
} HeapInfo;

typedef struct {
    int x, y, z;
} Vec3;

typedef struct {
    char pad0[0x68];
    u32 unk68_0 : 6;
    u32 unk68_6 : 1;
    u32 unk68_7 : 8;
    u32 lightMask : 4;
    u32 unk68_19 : 13;
    char pad6c[0x18];
    void *unk84;
    char pad88[4];
    void *unk8c;
    char pad90[0x300];
    void *unk390;
} Object3dViewView;

typedef struct {
    u32 unk0[26];
} ScriptObjectHeader;

typedef struct {
    const char *archive;
    const char *unk4;
    const char *unk8;
    const char *unkc;
    const char *unk10;
    const char *unk14;
    Vec3 pos;
    int unk24;
} ScriptModelData;

typedef struct {
    NarcHeader *file;
    char pad4[8];
    void *unkc;
    void *unk10;
    void *unk14;
    void *unk18;
    void *unk1c;
    Object3dViewView *object;
    short source;
    u16 borrowed : 1;
    u16 unk26_1 : 15;
} ScriptModelResources;

typedef struct {
    char pad0[0xc];
    short slot;
    u8 unke;
    u8 active : 1;
    u8 unkf_1 : 7;
} ScriptMotion;

typedef struct {
    ScriptObjectHeader header;
    ScriptModelData data;
    ScriptModelResources resources;
    Vec3 pos;
    Vec3 rot;
    Vec3 scale;
    int alpha;
    int unke0;
    int unke4;
    char pade8[0x18];
    ScriptMotion motions[6];
    char pad160[6];
    u16 active : 1;
    u16 visible : 1;
    u16 unk166_2 : 1;
    u16 unk166_3 : 2;
    u16 whiteDiffuse : 1;
    u16 unk166_6 : 2;
    u16 lightMask : 4;
    u16 unk166_12 : 4;
} Unk020059a4;

typedef Unk020059a4 UnkStruct_020227cc;

extern const char data_020699f8[];
extern const char data_020699fc[];
extern HeapInfo data_02096f64;
extern Script *func_0201ed7c(void);
extern void *Script_FindObject(Script *script, int type, int index);
extern void *func_0200ecd4(const char *path);
extern int func_020340cc(Archive *self, const char *name, NarcHeader *file);
extern int sprintf(char *dst, const char *fmt, ...);
extern void *func_02034048(const char *path);
extern Model *func_0200e38c(void *file);
extern void *func_0200db78(void *file);
extern char *func_02022ef0(Unk020059a4 *self);
extern Object3d *func_0200aab4(void *model, Object3d *parent, void *tracks, int mode);
extern void *func_0200ac08(void *model, void *tracks, int mode);
extern int func_0200a2a8(Object3dViewView *o, u32 mode, int val, int flag);
extern Object3d *func_0200ab2c(void *model, Object3d *parent);
extern Object3d *func_0200ace0(Model *model);
extern void func_02007320(Ov000TextureNode *p);
extern void NNS_FndFreeToExpHeap(char *o, void *p);
extern void *func_0200e2e8(void *file);
extern int func_0200a928(Object3dViewView *object, int mode, u32 val, int flag);
extern void *func_0200dd40(void *file);
extern int func_0200a4f0(Object3dViewView *o, u32 mode, int val, int flag);
extern void *func_0200e024(void *file);
extern int func_0200a750(Object3dViewView *object, u32 mode, u32 val, int flag);
extern int Archive_Unmount(void *self);

int func_02022370(UnkStruct_020227cc *model, const ScriptModelData *data, int source, int parent) {
    ScriptModelResources *resources;
    ScriptObjectHeader header;
    Archive archive;
    char name[0x20];
    Model *block;
    void *file;
    int i;

    header = model->header;
    MI_CpuClear32(model, sizeof(*model));
    model->header = header;
    model->data = *data;
    model->pos = data->pos;
    model->rot.x = 0;
    model->rot.y = 0;
    model->rot.z = 0;
    model->scale.x = 0x1000;
    model->scale.y = 0x1000;
    model->scale.z = 0x1000;
    model->alpha = 0x1f0;
    model->unke0 = 0;
    model->unke4 = 0;
    model->unk166_2 = 0;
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
        Unk020059a4 *other = Script_FindObject(func_0201ed7c(), 3, source);

        resources->file = other->resources.file;
        resources->source = source;
        resources->borrowed = 1;
    } else {
        resources->file = func_0200ecd4(data->archive);
        resources->borrowed = 0;
    }
    if (!func_020340cc(&archive, data_020699f8, resources->file)) {
        return 0;
    }
    sprintf(name, data_020699fc, data->unk4);
    resources->unkc = func_02034048(name);
    block = func_0200e38c(resources->unkc);
    if (data->unk14) {
        void *tracks;

        sprintf(name, data_020699fc, data->unk14);
        file = func_02034048(name);
        tracks = func_0200db78(file);
        resources->unk1c = file;
        if (parent >= 0) {
            resources->object = (Object3dViewView *)func_0200aab4(block, (Object3d *)((Object3dViewView *)func_02022ef0(Script_FindObject(func_0201ed7c(), 3, parent))), tracks, 1);
        } else {
            resources->object = func_0200ac08(block, tracks, 1);
        }
        func_0200a2a8(resources->object, 0, 0, 1);
        func_0200a2a8(resources->object, 1, 0, 1);
    } else if (parent >= 0) {
        resources->object = (Object3dViewView *)func_0200ab2c(block, (Object3d *)((Object3dViewView *)func_02022ef0(Script_FindObject(func_0201ed7c(), 3, parent))));
    } else {
        resources->object = (Object3dViewView *)func_0200ace0(block);
    }
    func_02007320((Ov000TextureNode *)block);
    NNS_FndFreeToExpHeap(data_02096f64.unk2c, block);
    resources->object->unk68_6 = 1;
    resources->object->lightMask = model->lightMask;
    if (data->unk8) {
        sprintf(name, data_020699fc, data->unk8);
        file = func_02034048(name);
        resources->object->unk84 = func_0200e2e8(file);
        resources->unk10 = file;
        func_0200a928(resources->object, 0, 0, 1);
        func_0200a928(resources->object, 1, 0, 1);
    }
    if (data->unkc) {
        sprintf(name, data_020699fc, data->unkc);
        file = func_02034048(name);
        resources->object->unk390 = func_0200dd40(file);
        resources->unk14 = file;
        func_0200a4f0(resources->object, 0, 0, 1);
        func_0200a4f0(resources->object, 1, 0, 1);
    }
    if (data->unk10) {
        sprintf(name, data_020699fc, data->unk10);
        file = func_02034048(name);
        resources->object->unk8c = func_0200e024(file);
        resources->unk18 = file;
        func_0200a750(resources->object, 0, 0, 1);
        func_0200a750(resources->object, 1, 0, 1);
    }
    Archive_Unmount(&archive);
    return 1;
}
