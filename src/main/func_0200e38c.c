#include "game/memory_clear.h"
#include "game/object3d.h"

typedef struct {
    char pad0[0x2c];
    void *unk2c;
} HeapInfo;

typedef struct {
    char format;
    char pad1[3];
    short width, height;
    const void *pixels;
    unsigned int pixelBytes;
    const void *extra;
    int extraBytes;
    unsigned int address;
    int opaque;
} ModelTextureView;

typedef struct {
    int format;
    short width, height;
    int pixelOffset, pixelBytes, extraOffset, extraBytes, opaque, unk1c;
} FileTextureView;

typedef struct {
    const void *colours;
    unsigned int size, address;
} ModelPaletteView;

typedef struct {
    int offset, size;
} FilePaletteView;

typedef struct {
    void *commands;
    unsigned int size;
} DisplayListView;

typedef struct { char pad0[0x58]; } ModelMaterial;
typedef struct { char pad0[0x6c]; } ModelNodeView;

typedef struct {
    ModelMaterial *materials;
    DisplayListView *displayLists;
    ModelNodeView *nodes;
    int *matrixNodes;
    unsigned char *drawIndices;
    ModelTextureView *textures;
    ModelPaletteView *palettes;
    int matrixCount, textureCount, paletteCount, unk28, scaleShift;
} Object;

typedef struct {
    char pad0[0x20];
    int materialCount, materialOffset;
    int displayListCount, displayListOffset;
    int nodeCount, nodeOffset;
    int matrixCount, matrixNodeOffset;
    int drawIndexCount, drawIndexOffset;
    int textureCount, textureOffset;
    int paletteCount, paletteOffset;
    int unk58, scaleShift;
} ModelFile;

extern HeapInfo data_02096f64;
extern void *NNS_FndAllocFromExpHeapEx(void *heap, unsigned int requested, int align);
extern void func_02007564(void *block, int group);
extern int Object3d_CopyNodeIndices(void *dst, const void *src, int count);
extern int Object3d_CopyMaterials(void *dst, const void *src, int count);
extern int func_0200e740(void *dst, const void *src, int count);
extern int func_0200e6c0(ModelTextureView *dst, FileTextureView *src, char *base, unsigned int count);
extern int func_0200e67c(ModelPaletteView *dest, FilePaletteView *src, char *base, unsigned int count);
extern int Object3d_CopyDisplayLists(DisplayList *dst, const void *src, void *fileBase, unsigned count);
extern int Object3d_CopyDrawIndices(unsigned char *dst, const unsigned int *src, unsigned int count);
extern int func_0200eb2c(Object *object);

static inline void *AllocBlock(int size) {
    void *block = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, size, 0x20);

    if (block) {
        func_02007564(block, 0);
    }
    return block;
}

Object *func_0200e38c(ModelFile *file) {
    Object *model = AllocBlock(sizeof(Object));

    if (model) {
        MI_CpuClear32(model, sizeof(Object));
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
        func_0200e740(model->nodes, (char *)file + file->nodeOffset,
            file->nodeCount);
        if (file->textureCount > 0) {
            model->textures = AllocBlock(file->textureCount * sizeof(*model->textures));
            if (!model->textures) {
                goto freeModel;
            }
            func_0200e6c0(model->textures, (FileTextureView *)((char *)file + file->textureOffset),
                (char *)file, file->textureCount);
        }
        if (file->paletteCount > 0) {
            model->palettes = AllocBlock(file->paletteCount * sizeof(*model->palettes));
            if (!model->palettes) {
                goto freeModel;
            }
            func_0200e67c(model->palettes, (FilePaletteView *)((char *)file + file->paletteOffset),
                (char *)file, file->paletteCount);
        }
        model->displayLists = AllocBlock(file->displayListCount * sizeof(*model->displayLists));
        if (!model->displayLists) {
            goto freeModel;
        }
        Object3d_CopyDisplayLists((DisplayList *)model->displayLists, (char *)file + file->displayListOffset, file, file->displayListCount);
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
        func_0200eb2c(model);
    }
    return 0;
}
