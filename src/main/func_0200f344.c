#include "game/memory_clear.h"
#include "game/object3d.h"

int func_0200f344(void *item, Object3d *object, int kind, int useExistingAddress) {
    VramUpload *entry = &data_02184a68[data_02186228.nextUpload];
    ModelTexture *q = 0;
    TextureVram *g = &gTextureVram;
    u32 size;

    MI_CpuClear32(entry, sizeof(VramUpload));
    if (data_02186228.uploadCount >= 0x100) {
        return 0;
    }
    entry->item = item;
    entry->kind = kind;
    entry->object = object;
    entry->useExistingAddress = useExistingAddress;
    entry->acquire = 1;
    if (entry->useExistingAddress == 0) {
        object->uploading = 1;
        object->uploadCount++;
    }
    switch (entry->kind) {
    case 0:
        q = entry->item;
        entry->source = q->pixels;
        entry->size = q->pixelBytes;
        break;
    case 1: {
        ModelPalette *p = entry->item;
        entry->source = p->colours;
        entry->size = p->size;
        break;
    }
    default:
        return 0;
    }
    g->uploadCount++;
    g->nextUpload++;
    if (g->nextUpload >= 0x100) {
        g->nextUpload = 0;
    }
    size = entry->size;
    if (size > 0x4000) {
        const char *start = entry->source;
        int remain = size - 0x4000;
        u32 offset = 0x4000;

        entry->acquire = 0;
        entry->size = 0x4000;
        entry->offset = 0;
        while (remain != 0) {
            VramUpload *next = &g->uploads[g->nextUpload];

            MI_CpuClear32(next, sizeof(VramUpload));
            *next = *entry;
            next->size = remain;
            next->offset = offset;
            next->source = start + offset;
            if (next->size > 0x4000) {
                next->size = 0x4000;
            }
            remain -= 0x4000;
            offset += 0x4000;
            if (remain <= 0) {
                remain = 0;
                next->acquire = 1;
                if (entry->kind == 0 && q->format == 5) {
                    next->acquire = 0;
                }
            }
            if (entry->useExistingAddress == 0) {
                object->uploading = 1;
                object->uploadCount++;
            }
            g->uploadCount++;
            g->nextUpload++;
            if (g->nextUpload >= 0x100) {
                g->nextUpload = 0;
            }
        }
    }
    if (entry->kind == 0 && q->format == 5) {
        VramUpload *next = &g->uploads[g->nextUpload];

        MI_CpuClear32(next, sizeof(VramUpload));
        *next = *entry;
        next->compressedExtra = 1;
        entry->acquire = 0;
        next->source = q->extra;
        next->size = q->extraBytes;
        next->acquire = 1;
        if (next->useExistingAddress == 0) {
            object->uploading = 1;
            object->uploadCount++;
        }
        g->uploadCount++;
        g->nextUpload++;
        if (g->nextUpload >= 0x100) {
            g->nextUpload = 0;
        }
    }
    return 1;
}
