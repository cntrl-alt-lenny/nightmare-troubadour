#include "game/memory_clear.h"

typedef unsigned int u32;

typedef struct ListNode {
    struct ListNode *next;
    struct ListNode *prev;
} ListNode;

typedef struct VramBlock {
    struct VramBlock *next;
    struct VramBlock *prev;
    const void *source;
    u32 unkc_0 : 1;
    u32 locked : 1;
    u32 notShared : 1;
    u32 users : 9;
    u32 address : 20;
    char pad10[4];
} VramBlock;

typedef struct {
    char format;
    char pad1[0xb];
    u32 pixelBytes;
    char pad10[8];
    u32 address;
} ModelTexture;

typedef struct {
    const void *colours;
    char pad4[4];
    u32 address;
} ModelPalette;

typedef struct {
    u32 start;
    u32 end;
} VramRange;

typedef struct {
    char pad0[0x1900];
    VramBlock *textures[3];
    VramBlock *compressed;
    VramBlock *palettes;
    u32 rangeCount;
    VramRange ranges[3];
} TextureVram;

extern TextureVram gTextureVram;
extern int List_Unlink(ListNode *node);
extern void func_0200ed30(void);

int func_0200fa20(void *item, VramBlock *block, int kind) {
    TextureVram *vram = &gTextureVram;
    ModelTexture *texture = 0;
    ModelPalette *palette = 0;
    VramBlock **head;

    if (item == 0) {
        return 0;
    }
    if (block == 0) {
        return 0;
    }
    if (block->users != 0) {
        block->users--;
    }
    if (block->users != 0) {
        return 1;
    }
    if (block->locked != 0) {
        return 1;
    }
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
    if (texture != 0) {
        if (texture->format == 5) {
            head = &vram->compressed;
        } else {
            int found = -1;
            u32 i;

            for (i = 0; i < vram->rangeCount; i++) {
                if (texture->address >= vram->ranges[i].start &&
                    texture->address + texture->pixelBytes <= vram->ranges[i].end) {
                    found = i;
                    break;
                }
            }
            if (found < 0) {
                func_0200ed30();
                for (;;) {
                }
            }
            head = &vram->textures[found];
        }
    } else if (palette != 0) {
        head = &vram->palettes;
    }
    if (*head == block) {
        *head = block->next;
    }
    List_Unlink((ListNode *)block);
    MI_CpuClear32(block, sizeof(VramBlock));
    return 1;
}
