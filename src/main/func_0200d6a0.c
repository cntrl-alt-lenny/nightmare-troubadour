#include "game/object3d.h"

typedef struct ListNode ListNode;

extern void DC_FlushRange(const void *start, u32 size);
extern void GX_BeginLoadTex(void);
extern void GX_LoadTex(const void *src, u32 offset, u32 size);
extern void GX_EndLoadTex(void);
extern VramBlock *func_0200ff78(ModelTexture *query);
extern int List_Unlink(ListNode *node);

int func_0200d6a0(void) {
    u32 address;
    ModelTexture *texture;
    VramBlock *block;
    VramBlock *first;
    Object3d *object = data_02117d28;
    int i;

    for (i = 0; i < 0x80; i++, object++) {
        if (object->parent == 0 && !object->uploading && object->used && object->ready &&
            object->textureMovePending) {
            ModelTexture *textures = object->model.textures;
            PendingMove *move = &object->textureMove;

            texture = &textures[move->index];
            address = move->address;
            DC_FlushRange(texture->pixels, texture->pixelBytes);
            GX_BeginLoadTex();
            GX_LoadTex(texture->pixels, address, texture->pixelBytes);
            if (texture->format == 5) {
                GX_LoadTex(texture->extra, (address >> 1) + 0x20000, texture->extraBytes);
            }
            GX_EndLoadTex();
            block = func_0200ff78(texture);
            block->address = address;
            texture->address = address;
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
            object->textureMovePending = 0;
            return 1;
        }
    }
    return 0;
}
