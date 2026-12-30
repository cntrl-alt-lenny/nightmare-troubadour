#include "../game/object3d.h"

typedef struct ListNode ListNode;

extern void func_020484c8(const void *start, u32 size);
extern void GX_BeginLoadTexPltt(void);
extern void GX_LoadTexPltt(const void *source, unsigned int offset, unsigned int size);
extern void GX_EndLoadTexPltt(void);
extern VramBlock *func_0200fc80(ModelPalette *palette);
extern int List_Unlink(ListNode *node);

int func_0200d284(void) {
    u32 address;
    ModelPalette *palette;
    VramBlock *block;
    VramBlock *first;
    Object3d *object = data_0211636c;
    int i;

    for (i = 0; i < 0x80; i++, object++) {
        if (object->parent == 0 && !object->uploading && object->used && object->ready &&
            object->paletteMovePending) {
            ModelPalette *palettes = object->model.palettes;
            PendingMove *move = &object->paletteMove;

            palette = &palettes[move->index];
            address = move->address;
            func_020484c8(palette->colours, palette->size);
            GX_BeginLoadTexPltt();
            GX_LoadTexPltt(palette->colours, address, palette->size);
            GX_EndLoadTexPltt();
            block = func_0200fc80(palette);
            block->address = address;
            palette->address = address;
            if (block->prev == 0) {
                first = 0;
            } else {
                first = block;
                while (first->prev != 0) {
                    first = first->prev;
                }
            }
            List_Unlink((ListNode *)block);
            TextureVram_InsertByAddress(block, first);
            object->paletteMovePending = 0;
            return 1;
        }
    }
    return 0;
}
