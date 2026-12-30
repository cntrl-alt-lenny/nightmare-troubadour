#include "../game/main_shared.h"
#include <nitro/mi.h>
#include "../game/object3d.h"

struct ModelFile {
    char pad0[0x20];
    int materialCount, materialOffset;
    int displayListCount, displayListOffset;
    int nodeCount, nodeOffset;
    int matrixCount, matrixNodeOffset;
    int drawIndexCount, drawIndexOffset;
    int textureCount, textureOffset;
    int paletteCount, paletteOffset;
    int unk58, scaleShift;
};

extern void *NNS_FndAllocFromExpHeapEx(void *heap, unsigned int requested, int align);
extern void func_02007458(void *block, int group);
extern int Object3d_CopyNodeIndices(void *dst, const void *src, int count);
extern int Object3d_CopyMaterials(void *dst, const void *src, int count);
extern int func_0200e54c(void *dst, const void *src, int count);
extern int func_0200e4cc(ModelTexture *dst, FileTexture *src, char *base, unsigned int count);
extern int func_0200e488(ModelPalette *dest, FilePalette *src, char *base, unsigned int count);
extern int Object3d_CopyDisplayLists(DisplayList *dst, const void *src, void *fileBase, unsigned count);
extern int Object3d_CopyDrawIndices(unsigned char *dst, const unsigned int *src, unsigned int count);
extern int func_0200e938(Model *object);

static inline void *AllocBlock(int size) {
    void *block = NNS_FndAllocFromExpHeapEx(data_02095644.unk2c, size, 0x20);

    if (block) {
        func_02007458(block, 0);
    }
    return block;
}

Model *func_0200e198(ModelFile *file) {
    Model *model = AllocBlock(sizeof(Model));

    if (model) {
        MI_CpuClear32(model, sizeof(Model));
        model->matrixCount = file->matrixCount;
        model->textureCount = file->textureCount;
        model->paletteCount = file->paletteCount;
        model->unk28 = file->unk58;
        model->scaleShift = file->scaleShift;
        model->matrixNodes = AllocBlock(file->matrixCount * sizeof(*model->matrixNodes));
        if (!model->matrixNodes) {
            goto freeModel;
        }
        Object3d_CopyNodeIndices(model->matrixNodes, (char *)file + file->matrixNodeOffset,
            file->matrixCount);
        model->materials = AllocBlock(file->materialCount * sizeof(*model->materials));
        if (!model->materials) {
            goto freeModel;
        }
        Object3d_CopyMaterials(model->materials, (char *)file + file->materialOffset,
            file->materialCount);
        model->nodes = AllocBlock(file->nodeCount * sizeof(*model->nodes));
        if (!model->nodes) {
            goto freeModel;
        }
        func_0200e54c(model->nodes, (char *)file + file->nodeOffset,
            file->nodeCount);
        if (file->textureCount > 0) {
            model->textures = AllocBlock(file->textureCount * sizeof(*model->textures));
            if (!model->textures) {
                goto freeModel;
            }
            func_0200e4cc(model->textures, (FileTexture *)((char *)file + file->textureOffset),
                (char *)file, file->textureCount);
        }
        if (file->paletteCount > 0) {
            model->palettes = AllocBlock(file->paletteCount * sizeof(*model->palettes));
            if (!model->palettes) {
                goto freeModel;
            }
            func_0200e488(model->palettes, (FilePalette *)((char *)file + file->paletteOffset),
                (char *)file, file->paletteCount);
        }
        model->displayLists = AllocBlock(file->displayListCount * sizeof(*model->displayLists));
        if (!model->displayLists) {
            goto freeModel;
        }
        Object3d_CopyDisplayLists(model->displayLists, (char *)file + file->displayListOffset, file, file->displayListCount);
        model->drawIndices = AllocBlock(file->drawIndexCount);
        if (!model->drawIndices) {
            goto freeModel;
        }
        Object3d_CopyDrawIndices(model->drawIndices, (unsigned int *)((char *)file + file->drawIndexOffset),
            file->drawIndexCount);
    }
    return model;

freeModel: /* Release the partially built model after any allocation failure. */
    if (model) {
        func_0200e938(model);
    }
    return 0;
}
