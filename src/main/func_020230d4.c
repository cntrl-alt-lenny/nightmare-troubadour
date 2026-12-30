#include "game/script_state.h"

typedef struct {
    u32 *pc;
    int timer;
    char pad8[0x60];
} ScriptObjectStateView;

typedef struct {
    int x, y, z;
} ScriptVec;

typedef struct {
    ScriptVec from;
    short slot;
    char kind;
    u8 active : 1;
} ScriptMotion;

typedef struct {
    char pad0[4];
    void *unk4;
    void *unk8;
    char *texture;
    char unk10;
    u8 unk11;
    u8 unk12;
    u8 unk13;
    int textureAddress;
    int paletteAddress;
    ScriptVec pos;
    int flags;
} ScriptMeshData;

typedef struct {
    const char *archive;
    const char *unk4;
    const char *unk8;
    const char *unkC;
    const char *unk10;
    const char *unk14;
    ScriptVec pos;
    int unk24;
} ScriptModelData;

typedef struct {
    char pad0[0x68];
    u32 unk68_0 : 1;
    u32 unk68_1 : 1;
    u32 unk68_2 : 30;
} ScriptModelResource;

typedef ScriptModelResource Object3d;
typedef ScriptModelResource Object;

typedef struct {
    ScriptObjectStateView state;
    ScriptMeshData mesh;
    char pad94[0x1c];
    ScriptModelResource *unkB0;
    char padB4[4];
    ScriptVec pos, rot, scale, alpha, shake, brightness;
    ScriptMotion motions[6];
    char pad160[6];
    u16 active : 1;
    u16 unk166_1 : 1;
    u16 unk166_2 : 1;
    u16 unk166_3 : 1;
    u16 unk166_4 : 1;
    u16 unk166_5 : 1;
    u16 unk166_6 : 1;
    u16 unk166_7 : 9;
} ScriptModel;

typedef ScriptModel UnkStruct_020227cc;

typedef struct {
    char format;
    char pad1[3];
    u16 width;
    u16 height;
    char pad8[0x14];
    u32 opaque;
} ModelTexture;

typedef struct {
    ScriptModel models[0x80];
    ModelTexture texture;
} ScriptModels;

extern ScriptModels data_02190a94;
extern int data_020699d8[];

extern int func_02022d8c(ScriptModel *model, const ScriptMeshData *mesh);
extern int func_02022370(UnkStruct_020227cc *model, const ScriptModelData *data, int source, int parent);
extern int func_02022d0c(ScriptModel *model);
extern int func_0202226c(ScriptModel *model);
extern int func_0201fbf8(ScriptObjectStateView *object, ScriptMotion *motion, ScriptVec *value);
extern int func_0200d2e0(Object3d *object, int index, int amount);
extern int func_020202a8(int index);
extern int func_020227e0(ScriptModel *model);
extern int func_02021b18(ScriptModel *model, int index, int on);
extern int Object3d_SetAlphaScaleMask(Object3d *object, int bit, int enabled);
extern int Object3d_SetZeroAlphaMask(Object3d *object, int bit, int enabled);
extern int func_0200d128(Object *object, int bit, int enabled);
extern int func_02021ebc(ScriptModel *model, int mode, u32 flag, u32 val);
extern int func_02021cbc(ScriptModel *model, int slot, u32 flags, const ScriptModelData *data);
extern int func_02021bc4(ScriptModel *model, int slot, u32 flags);
extern int func_0200d874(Object3d *object, int index, int address, ModelTexture *texture);
extern int func_0200d65c(Object *object, int index, int address);
extern int func_0200d808(Object *object, int index, u32 address, int mode);
extern int func_0200d5c4(Object3d *object, int index, u32 address, int mode);
extern int func_02020324(ScriptObjectState *object);
extern int func_0201fa80(ScriptObjectStateView *object, ScriptMotion *motion, ScriptVec *value);

int func_020230d4(ScriptModel *model) {
    int stop = 0;
    ScriptObjectStateView *object = &model->state;
    u32 *start = object->pc;
    u32 word;
    int index;
    int value;
    ScriptMeshData mesh;
    ScriptVec *pos;
    const ScriptMeshData *src;
    ScriptModels *models = &data_02190a94;
    ModelTexture *texture;

    while (!stop && !func_02020324((ScriptObjectState *)object)) {
        word = object->pc[0];
        switch (word >> 24) {
        case 0x40:
            index = ScriptObject_ReadOperand((ScriptObjectState *)object, (word >> 16) & 0xff, word & 0xffff);
            func_02022d8c(model, &((const ScriptMeshData *)object->pc[1])[index]);
            object->pc += 2;
            break;
        case 0x41:
            index = ScriptObject_ReadOperand((ScriptObjectState *)object, (word >> 16) & 0xff, word & 0xffff);
            mesh = ((const ScriptMeshData *)object->pc[1])[index];
            mesh.textureAddress += object->pc[2];
            mesh.paletteAddress += object->pc[3];
            func_02022d8c(model, &mesh);
            object->pc += 4;
            break;
        case 0x42:
            index = ScriptObject_ReadOperand((ScriptObjectState *)object, (word >> 16) & 0xff, word & 0xffff);
            func_02022370((UnkStruct_020227cc *)model, &((const ScriptModelData *)object->pc[1])[index], -1, -1);
            object->pc += 2;
            break;
        case 0x43:
            index = ScriptObject_ReadOperand((ScriptObjectState *)object, (word >> 16) & 0xff, word & 0xffff);
            func_02022370((UnkStruct_020227cc *)model, &((const ScriptModelData *)object->pc[1])[index], (short)object->pc[2], (short)(object->pc[2] >> 16));
            object->pc += 3;
            break;
        case 0x44:
            if (model->unk166_2) {
                func_02022d0c(model);
                object->pc++;
            } else if (model->unkB0 && model->unkB0->unk68_1) {
                stop = 1;
            } else {
                func_0202226c(model);
                object->pc++;
            }
            break;
        case 0x45:
            model->unk166_1 = (u16)ScriptObject_ReadOperand((ScriptObjectState *)object, (word >> 16) & 0xff, word & 0xffff);
            object->pc++;
            break;
        case 0x46:
            pos = &model->pos;
            pos->x = (short)ScriptObject_ReadOperand((ScriptObjectState *)object, (object->pc[0] >> 16) & 0xff, object->pc[1] & 0xffff) << 4;
            pos->y = (short)ScriptObject_ReadOperand((ScriptObjectState *)object, (object->pc[0] >> 16) & 0xff, (object->pc[1] >> 16) & 0xffff) << 4;
            pos->z = (short)ScriptObject_ReadOperand((ScriptObjectState *)object, (object->pc[0] >> 16) & 0xff, object->pc[2] & 0xffff) << 4;
            model->motions[0].from = *pos;
            object->pc += 3;
            break;
        case 0x47:
            if (func_0201fbf8(object, &model->motions[0], &model->pos)) {
                stop = 1;
            }
            break;
        case 0x48:
            if (func_0201fbf8(object, &model->motions[1], &model->rot)) {
                stop = 1;
            }
            break;
        case 0x49:
            if (func_0201fbf8(object, &model->motions[2], &model->scale)) {
                stop = 1;
            }
            break;
        case 0x4a:
            if (func_0201fbf8(object, &model->motions[3], &model->alpha)) {
                stop = 1;
            }
            break;
        case 0x4b:
            model->motions[4].kind = 1;
            if (func_0201fbf8(object, &model->motions[4], &model->shake)) {
                stop = 1;
            }
            break;
        case 0x4c:
            if (func_0201fbf8(object, &model->motions[5], &model->brightness)) {
                stop = 1;
            }
            break;
        case 0x4d:
            index = ScriptObject_ReadOperand((ScriptObjectState *)object, (word >> 20) & 15, word & 0xffff);
            if (!model->unk166_2) {
                value = ScriptObject_ReadOperand((ScriptObjectState *)object, (object->pc[0] >> 16) & 15, object->pc[1] & 0xffff);
                func_0200d2e0(model->unkB0, index, (short)value);
            }
            object->pc += 2;
            break;
        case 0x4e:
            switch ((word >> 16) & 15) {
            case 0:
                model->mesh.texture = (char *)object->pc[1];
                object->pc += 2;
                break;
            case 1:
                index = ScriptObject_ReadOperand((ScriptObjectState *)object, (word >> 20) & 15, word & 0xffff);
                model->mesh.texture = ((char **)object->pc[1])[index];
                object->pc += 2;
                break;
            case 2:
                index = ScriptObject_ReadOperand((ScriptObjectState *)object, (word >> 20) & 15, word & 0xffff);
                model->mesh.texture = (char *)func_020202a8(index);
                object->pc++;
                break;
            }
            func_020227e0(model);
            break;
        case 0x4f:
            index = ScriptObject_ReadOperand((ScriptObjectState *)object, (word >> 16) & 0xff, word & 0xffff);
            model->mesh.unk4 = ((const ScriptMeshData *)object->pc[1])[index].unk4;
            object->pc += 2;
            break;
        case 0x50:
            index = ScriptObject_ReadOperand((ScriptObjectState *)object, (word >> 16) & 0xff, word & 0xffff);
            model->mesh.unk8 = ((const ScriptMeshData *)object->pc[1])[index].unk8;
            object->pc += 2;
            break;
        case 0x51:
            model->unk166_3 = (u16)ScriptObject_ReadOperand((ScriptObjectState *)object, (word >> 16) & 0xff, word & 0xffff);
            object->pc++;
            break;
        case 0x52:
            model->unk166_4 = (u16)ScriptObject_ReadOperand((ScriptObjectState *)object, (word >> 16) & 0xff, word & 0xffff);
            object->pc++;
            break;
        case 0x53:
            model->unk166_5 = (u16)ScriptObject_ReadOperand((ScriptObjectState *)object, (word >> 16) & 0xff, word & 0xffff);
            object->pc++;
            break;
        case 0x54:
            model->unk166_6 = (u16)ScriptObject_ReadOperand((ScriptObjectState *)object, (word >> 16) & 0xff, word & 0xffff);
            object->pc++;
            break;
        case 0x55:
            index = (short)ScriptObject_ReadOperand((ScriptObjectState *)object, (word >> 20) & 15, word & 0xffff);
            value = ScriptObject_ReadOperand((ScriptObjectState *)object, (object->pc[0] >> 16) & 15, object->pc[1] & 0xffff);
            func_02021b18(model, index, value);
            object->pc += 2;
            break;
        case 0x56:
            index = (short)ScriptObject_ReadOperand((ScriptObjectState *)object, (word >> 20) & 15, word & 0xffff);
            value = ScriptObject_ReadOperand((ScriptObjectState *)object, (object->pc[0] >> 16) & 15, object->pc[1] & 0xffff);
            Object3d_SetAlphaScaleMask(model->unkB0, index, value);
            object->pc += 2;
            break;
        case 0x57:
            index = (short)ScriptObject_ReadOperand((ScriptObjectState *)object, (word >> 20) & 15, word & 0xffff);
            value = ScriptObject_ReadOperand((ScriptObjectState *)object, (object->pc[0] >> 16) & 15, object->pc[1] & 0xffff);
            Object3d_SetZeroAlphaMask(model->unkB0, index, value);
            object->pc += 2;
            break;
        case 0x58:
            index = (short)ScriptObject_ReadOperand((ScriptObjectState *)object, (word >> 20) & 15, word & 0xffff);
            value = ScriptObject_ReadOperand((ScriptObjectState *)object, (object->pc[0] >> 16) & 15, object->pc[1] & 0xffff);
            func_0200d128(model->unkB0, index, value);
            object->pc += 2;
            break;
        case 0x59:
            value = ScriptObject_ReadOperand((ScriptObjectState *)object, (object->pc[0] >> 16) & 15, object->pc[1] & 0xffff);
            func_02021ebc(model, object->pc[0] & 0xffff, (object->pc[1] >> 16) & 0xffff, value);
            object->pc += 2;
            break;
        case 0x5a:
            index = ScriptObject_ReadOperand((ScriptObjectState *)object, (word >> 16) & 0xff, object->pc[1] & 0xffff);
            func_02021cbc(model, object->pc[1] >> 24, (object->pc[1] >> 16) & 0xff,
                &((const ScriptModelData *)object->pc[2])[index]);
            object->pc += 3;
            break;
        case 0x5b:
            func_02021bc4(model, (char)(word >> 8), word & 0xff);
            object->pc++;
            break;
        case 0x5c:
            texture = &models->texture;
            index = ScriptObject_ReadOperand((ScriptObjectState *)object, (word >> 16) & 0xff, word & 0xffff);
            src = &((const ScriptMeshData *)object->pc[1])[index];
            texture->format = src->unk10;
            texture->width = data_020699d8[src->unk11];
            texture->height = data_020699d8[src->unk12];
            texture->opaque = (src->unk13 & 1) ? 0 : 1;
            object->pc += 2;
            break;
        case 0x5d:
            index = ScriptObject_ReadOperand((ScriptObjectState *)object, (word >> 16) & 0xff, word & 0xffff);
            if (!model->unk166_2) {
                func_0200d874(model->unkB0, index, object->pc[1], &models->texture);
            }
            object->pc += 2;
            break;
        case 0x5e:
            index = ScriptObject_ReadOperand((ScriptObjectState *)object, (word >> 16) & 0xff, word & 0xffff);
            if (!model->unk166_2) {
                func_0200d65c(model->unkB0, index, object->pc[1]);
            }
            object->pc += 2;
            break;
        case 0x5f:
            index = ScriptObject_ReadOperand((ScriptObjectState *)object, (word >> 16) & 0xff, (object->pc[1] >> 16) & 0xffff);
            if (!model->unk166_2) {
                func_0200d808(model->unkB0, index, object->pc[2], object->pc[1] & 0xffff);
            }
            object->pc += 3;
            break;
        case 0x60:
            index = ScriptObject_ReadOperand((ScriptObjectState *)object, (word >> 16) & 0xff, (object->pc[1] >> 16) & 0xffff);
            if (!model->unk166_2) {
                func_0200d5c4(model->unkB0, index, object->pc[2], object->pc[1] & 0xffff);
            }
            object->pc += 3;
            break;
        }
        if (object->pc != start) {
            object->timer = 0;
        }
    }
    if (model->active) {
        if (model->motions[0].active) {
            func_0201fa80(object, &model->motions[0], &model->pos);
        }
        if (model->motions[1].active) {
            func_0201fa80(object, &model->motions[1], &model->rot);
        }
        if (model->motions[2].active) {
            func_0201fa80(object, &model->motions[2], &model->scale);
        }
        if (model->motions[3].active) {
            func_0201fa80(object, &model->motions[3], &model->alpha);
        }
        if (model->motions[4].active) {
            func_0201fa80(object, &model->motions[4], &model->shake);
        }
        if (model->motions[5].active) {
            func_0201fa80(object, &model->motions[5], &model->brightness);
        }
    }
    object->timer++;
    return 1;
}
