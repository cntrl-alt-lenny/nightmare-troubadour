#include "game/memory_clear.h"
#include "game/object3d.h"

typedef struct ListNode {
    struct ListNode *next;
    struct ListNode *prev;
} ListNode;

extern int List_Unlink(ListNode *node);
extern void func_0200ed30(void);

int func_0200fa20(void *item, struct VramBlock *block, int kind) {
    TextureVram *vram = &gTextureVram;
    ModelTexture *texture = 0;
    ModelPalette *palette = 0;
    struct VramBlock **head;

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
    MI_CpuClear32(block, sizeof(struct VramBlock));
    return 1;
}
