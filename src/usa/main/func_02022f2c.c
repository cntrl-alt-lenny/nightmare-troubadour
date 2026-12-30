#include "../game/script_player.h"
#include "../game/script_objects.h"

extern int data_02068d98[];

extern int func_02022be4(ScriptModel *model, const ScriptMeshData *mesh);
extern int func_020221c8(ScriptModel *model, const ScriptModelData *data, int source, int parent);
extern int func_02022b64(ScriptModel *model);
extern int func_020220c4(ScriptModel *model);
extern int func_0201fa50(ScriptObjectState *object, ScriptMotion *motion, ScriptVec *value);
extern int func_0200d12c(Object3d *object, int index, int amount);
extern int func_02022638(ScriptModel *model);
extern int func_02021970(ScriptModel *model, int index, int on);
extern int Object3d_SetAlphaScaleMask(Object3d *object, int bit, int enabled);
extern int Object3d_SetZeroAlphaMask(Object3d *object, int bit, int enabled);
extern int func_0200cf74(Object3d *object, int bit, int enabled);
extern int func_02021d14(ScriptModel *model, int mode, u32 flag, u32 val);
extern int func_02021b14(ScriptModel *model, int slot, u32 flags, const ScriptModelData *data);
extern int func_02021a1c(ScriptModel *model, int slot, u32 flags);
extern int func_0200d6c0(Object3d *object, int index, int address, ModelTexture *texture);
extern int func_0200d4a8(Object3d *object, int index, int address);
extern int func_0200d654(Object3d *object, int index, u32 address, int mode);
extern int func_0200d410(Object3d *object, int index, u32 address, int mode);
extern int func_0202017c(ScriptObjectState *object);
extern int func_0201f8d8(ScriptObjectState *object, ScriptMotion *motion, ScriptVec *value);

int func_02022f2c(ScriptModel *model) {
    int stop = 0;
    ScriptObjectState *object = &model->state;
    u32 *start = object->pc;
    u32 word;
    int index;
    int value;
    ScriptMeshData mesh;
    ScriptVec *pos;
    const ScriptMeshData *src;
    ScriptModels *models = &data_0218f1d4;
    ModelTexture *texture;

    while (!stop && !func_0202017c(object)) {
        word = object->pc[0];
        switch (word >> 24) {
        case 0x40:
            index = ScriptObject_ReadOperand(object, (word >> 16) & 0xff, word & 0xffff);
            func_02022be4(model, &((const ScriptMeshData *)object->pc[1])[index]);
            object->pc += 2;
            break;
        case 0x41:
            index = ScriptObject_ReadOperand(object, (word >> 16) & 0xff, word & 0xffff);
            mesh = ((const ScriptMeshData *)object->pc[1])[index];
            mesh.textureAddress += object->pc[2];
            mesh.paletteAddress += object->pc[3];
            func_02022be4(model, &mesh);
            object->pc += 4;
            break;
        case 0x42:
            index = ScriptObject_ReadOperand(object, (word >> 16) & 0xff, word & 0xffff);
            func_020221c8(model, &((const ScriptModelData *)object->pc[1])[index], -1, -1);
            object->pc += 2;
            break;
        case 0x43:
            index = ScriptObject_ReadOperand(object, (word >> 16) & 0xff, word & 0xffff);
            func_020221c8(model, &((const ScriptModelData *)object->pc[1])[index], (short)object->pc[2], (short)(object->pc[2] >> 16));
            object->pc += 3;
            break;
        case 0x44:
            if (model->isMesh) {
                func_02022b64(model);
                object->pc++;
            } else if (model->resources.object && model->resources.object->uploading) {
                stop = 1;
            } else {
                func_020220c4(model);
                object->pc++;
            }
            break;
        case 0x45:
            model->visible = (u16)ScriptObject_ReadOperand(object, (word >> 16) & 0xff, word & 0xffff);
            object->pc++;
            break;
        case 0x46:
            pos = &model->pos;
            pos->x = (short)ScriptObject_ReadOperand(object, (object->pc[0] >> 16) & 0xff, object->pc[1] & 0xffff) << 4;
            pos->y = (short)ScriptObject_ReadOperand(object, (object->pc[0] >> 16) & 0xff, (object->pc[1] >> 16) & 0xffff) << 4;
            pos->z = (short)ScriptObject_ReadOperand(object, (object->pc[0] >> 16) & 0xff, object->pc[2] & 0xffff) << 4;
            model->motions[0].from = *pos;
            object->pc += 3;
            break;
        case 0x47:
            if (func_0201fa50(object, &model->motions[0], &model->pos)) {
                stop = 1;
            }
            break;
        case 0x48:
            if (func_0201fa50(object, &model->motions[1], &model->rot)) {
                stop = 1;
            }
            break;
        case 0x49:
            if (func_0201fa50(object, &model->motions[2], &model->scale)) {
                stop = 1;
            }
            break;
        case 0x4a:
            if (func_0201fa50(object, &model->motions[3], &model->alpha)) {
                stop = 1;
            }
            break;
        case 0x4b:
            model->motions[4].kind = 1;
            if (func_0201fa50(object, &model->motions[4], &model->shake)) {
                stop = 1;
            }
            break;
        case 0x4c:
            if (func_0201fa50(object, &model->motions[5], &model->brightness)) {
                stop = 1;
            }
            break;
        case 0x4d:
            index = ScriptObject_ReadOperand(object, (word >> 20) & 15, word & 0xffff);
            if (!model->isMesh) {
                value = ScriptObject_ReadOperand(object, (object->pc[0] >> 16) & 15, object->pc[1] & 0xffff);
                func_0200d12c(model->resources.object, index, (short)value);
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
                index = ScriptObject_ReadOperand(object, (word >> 20) & 15, word & 0xffff);
                model->mesh.texture = ((char **)object->pc[1])[index];
                object->pc += 2;
                break;
            case 2:
                index = ScriptObject_ReadOperand(object, (word >> 20) & 15, word & 0xffff);
                model->mesh.texture = func_02020100(index);
                object->pc++;
                break;
            }
            func_02022638(model);
            break;
        case 0x4f:
            index = ScriptObject_ReadOperand(object, (word >> 16) & 0xff, word & 0xffff);
            model->mesh.unk4 = ((const ScriptMeshData *)object->pc[1])[index].unk4;
            object->pc += 2;
            break;
        case 0x50:
            index = ScriptObject_ReadOperand(object, (word >> 16) & 0xff, word & 0xffff);
            model->mesh.unk8 = ((const ScriptMeshData *)object->pc[1])[index].unk8;
            object->pc += 2;
            break;
        case 0x51:
            model->billboard = (u16)ScriptObject_ReadOperand(object, (word >> 16) & 0xff, word & 0xffff);
            object->pc++;
            break;
        case 0x52:
            model->unscaled = (u16)ScriptObject_ReadOperand(object, (word >> 16) & 0xff, word & 0xffff);
            object->pc++;
            break;
        case 0x53:
            model->whiteDiffuse = (u16)ScriptObject_ReadOperand(object, (word >> 16) & 0xff, word & 0xffff);
            object->pc++;
            break;
        case 0x54:
            model->unk166_6 = (u16)ScriptObject_ReadOperand(object, (word >> 16) & 0xff, word & 0xffff);
            object->pc++;
            break;
        case 0x55:
            index = (short)ScriptObject_ReadOperand(object, (word >> 20) & 15, word & 0xffff);
            value = ScriptObject_ReadOperand(object, (object->pc[0] >> 16) & 15, object->pc[1] & 0xffff);
            func_02021970(model, index, value);
            object->pc += 2;
            break;
        case 0x56:
            index = (short)ScriptObject_ReadOperand(object, (word >> 20) & 15, word & 0xffff);
            value = ScriptObject_ReadOperand(object, (object->pc[0] >> 16) & 15, object->pc[1] & 0xffff);
            Object3d_SetAlphaScaleMask(model->resources.object, index, value);
            object->pc += 2;
            break;
        case 0x57:
            index = (short)ScriptObject_ReadOperand(object, (word >> 20) & 15, word & 0xffff);
            value = ScriptObject_ReadOperand(object, (object->pc[0] >> 16) & 15, object->pc[1] & 0xffff);
            Object3d_SetZeroAlphaMask(model->resources.object, index, value);
            object->pc += 2;
            break;
        case 0x58:
            index = (short)ScriptObject_ReadOperand(object, (word >> 20) & 15, word & 0xffff);
            value = ScriptObject_ReadOperand(object, (object->pc[0] >> 16) & 15, object->pc[1] & 0xffff);
            func_0200cf74(model->resources.object, index, value);
            object->pc += 2;
            break;
        case 0x59:
            value = ScriptObject_ReadOperand(object, (object->pc[0] >> 16) & 15, object->pc[1] & 0xffff);
            func_02021d14(model, object->pc[0] & 0xffff, (object->pc[1] >> 16) & 0xffff, value);
            object->pc += 2;
            break;
        case 0x5a:
            index = ScriptObject_ReadOperand(object, (word >> 16) & 0xff, object->pc[1] & 0xffff);
            func_02021b14(model, object->pc[1] >> 24, (object->pc[1] >> 16) & 0xff,
                &((const ScriptModelData *)object->pc[2])[index]);
            object->pc += 3;
            break;
        case 0x5b:
            func_02021a1c(model, (char)(word >> 8), word & 0xff);
            object->pc++;
            break;
        case 0x5c:
            texture = &models->texture;
            index = ScriptObject_ReadOperand(object, (word >> 16) & 0xff, word & 0xffff);
            src = &((const ScriptMeshData *)object->pc[1])[index];
            texture->format = src->format;
            texture->width = data_02068d98[src->widthIndex];
            texture->height = data_02068d98[src->heightIndex];
            texture->opaque = (src->unk13 & 1) ? 0 : 1;
            object->pc += 2;
            break;
        case 0x5d:
            index = ScriptObject_ReadOperand(object, (word >> 16) & 0xff, word & 0xffff);
            if (!model->isMesh) {
                func_0200d6c0(model->resources.object, index, object->pc[1], &models->texture);
            }
            object->pc += 2;
            break;
        case 0x5e:
            index = ScriptObject_ReadOperand(object, (word >> 16) & 0xff, word & 0xffff);
            if (!model->isMesh) {
                func_0200d4a8(model->resources.object, index, object->pc[1]);
            }
            object->pc += 2;
            break;
        case 0x5f:
            index = ScriptObject_ReadOperand(object, (word >> 16) & 0xff, (object->pc[1] >> 16) & 0xffff);
            if (!model->isMesh) {
                func_0200d654(model->resources.object, index, object->pc[2], object->pc[1] & 0xffff);
            }
            object->pc += 3;
            break;
        case 0x60:
            index = ScriptObject_ReadOperand(object, (word >> 16) & 0xff, (object->pc[1] >> 16) & 0xffff);
            if (!model->isMesh) {
                func_0200d410(model->resources.object, index, object->pc[2], object->pc[1] & 0xffff);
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
            func_0201f8d8(object, &model->motions[0], &model->pos);
        }
        if (model->motions[1].active) {
            func_0201f8d8(object, &model->motions[1], &model->rot);
        }
        if (model->motions[2].active) {
            func_0201f8d8(object, &model->motions[2], &model->scale);
        }
        if (model->motions[3].active) {
            func_0201f8d8(object, &model->motions[3], &model->alpha);
        }
        if (model->motions[4].active) {
            func_0201f8d8(object, &model->motions[4], &model->shake);
        }
        if (model->motions[5].active) {
            func_0201f8d8(object, &model->motions[5], &model->brightness);
        }
    }
    object->timer++;
    return 1;
}
