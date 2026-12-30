#include "game/memory_clear.h"
#include "game/object3d.h"

extern void func_0200ed30(void);

static inline int findRange(TextureVram *vram, ModelTexture *texture) {
    u32 i;
    int found = -1;

    for (i = 0; i < vram->rangeCount; i++) {
        if (texture->address >= vram->ranges[i].start
            && texture->address + texture->pixelBytes <= vram->ranges[i].end) {
            found = i;
            break;
        }
    }
    if (found < 0) {
        func_0200ed30();
        for (;;) {
        }
    }
    return found;
}

static inline struct VramBlock *findSlot(struct VramBlock *pool) {
    int i;

    for (i = 0; i < 64; i++) {
        if (pool[i].used == 0) {
            return &pool[i];
        }
    }
    return 0;
}

int func_0200fbe0(void *item, struct VramBlock *node, int kind, int locked, int notShared) {
    struct VramBlock *pool;
    struct VramBlock **head;
    ModelTexture *texture = 0;
    TextureVram *vram = &gTextureVram;
    ModelPalette *palette = 0;

    switch (kind) {
    case 0:
        texture = item;
        break;
    case 1:
        palette = item;
        break;
    default:
        return 0;
    }
    if (node != 0) {
        if (texture != 0) {
            texture->address = node->address;
        } else {
            palette->address = node->address;
        }
    } else {
        const void *source;
        u32 address, size;

        if (texture != 0) {
            if (texture->format == 5) {
                pool = vram->blocks[3];
                head = &vram->compressed;
            } else {
                int found = findRange(vram, texture);

                pool = vram->blocks[found];
                head = &vram->textures[found];
            }
            source = texture->pixels;
            address = texture->address;
            size = texture->pixelBytes;
        } else if (palette != 0) {
            size = palette->size;
            source = palette->colours;
            address = palette->address;
            pool = vram->blocks[4];
            head = &vram->palettes;
            if (size < 16) {
                size = 16;
            }
        }
        node = findSlot(pool);
        if (node == 0) {
            return 0;
        }
        MI_CpuClear32(node, sizeof(*node));
        node->source = source;
        node->used = 1;
        node->address = address;
        node->size = size;
        node->locked = locked;
        node->notShared = notShared;
        if (*head == 0) {
            *head = node;
        }
        if (node->address < (*head)->address) {
            (*head)->prev = node;
            node->next = *head;
            *head = node;
        } else {
            TextureVram_InsertByAddress(node, *head);
        }
    }
    node->users++;
    return 1;
}
