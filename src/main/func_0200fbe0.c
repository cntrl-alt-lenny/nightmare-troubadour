#include "game/memory_clear.h"

typedef unsigned int u32;

typedef struct VramBlock {
    struct VramBlock *next, *prev;
    const void *source;
    u32 used : 1;
    u32 locked : 1;
    u32 notShared : 1;
    u32 users : 9;
    u32 address : 20;
    u32 size;
} VramBlock;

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
} ModelTexture;

typedef struct {
    const void *colours;
    unsigned int size, address;
} ModelPalette;

typedef struct {
    u32 start, end;
} VramRange;

typedef struct {
    VramBlock blocks[5][64];
    VramBlock *textures[3];
    VramBlock *compressed;
    VramBlock *palettes;
    u32 rangeCount;
    VramRange ranges[3];
} TextureVram;

extern TextureVram gTextureVram;
extern void func_0200ed30(void);
extern VramBlock *TextureVram_InsertByAddress(VramBlock *block, VramBlock *after);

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

static inline VramBlock *findSlot(VramBlock *pool) {
    int i;

    for (i = 0; i < 64; i++) {
        if (pool[i].used == 0) {
            return &pool[i];
        }
    }
    return 0;
}

int func_0200fbe0(void *item, VramBlock *node, int kind, int locked, int notShared) {
    VramBlock *pool;
    VramBlock **head;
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
