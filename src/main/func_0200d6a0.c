typedef unsigned int u32;

typedef struct ListNode ListNode;

typedef struct VramBlock {
    struct VramBlock *next;
    struct VramBlock *prev;
    const void *source;
    u32 unkc_0 : 12;
    u32 address : 20;
} VramBlock;

typedef struct ModelTexture {
    char format;
    char pad1[7];
    void *pixels;
    u32 pixelBytes;
    void *extra;
    u32 extraBytes;
    u32 address;
    char pad1c[4];
} ModelTexture;

typedef struct Object3d {
    char pad0[0x14];
    ModelTexture *textures;
    char pad18[0x50];
    u32 used : 1;
    u32 uploading : 1;
    u32 ready : 1;
    u32 unk68_3 : 29;
    char pad6c[0x14];
    u32 unk80_0 : 25;
    u32 textureMovePending : 1;
    u32 paletteMovePending : 1;
    u32 paletteAdjusted : 1;
    u32 unk80_28 : 4;
    char pad84[0xcc8];
    /* The new address, then the index. */
    u32 textureMove[2];
    u32 paletteMove[2];
    void *paletteBackup;
    int adjustedPalette;
    struct Object3d *parent;
} Object3d;

extern Object3d data_02117d28[0x80];

extern void DC_FlushRange(void *start, u32 size);
extern void GX_BeginLoadTex(void);
extern void GX_LoadTex(const void *src, u32 offset, u32 size);
extern void GX_EndLoadTex(void);
extern VramBlock *func_0200ff78(ModelTexture *query);
extern int List_Unlink(ListNode *node);
extern VramBlock *TextureVram_InsertByAddress(VramBlock *block, VramBlock *after);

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
            ModelTexture *textures = object->textures;
            u32 *move = object->textureMove;

            texture = &textures[move[1]];
            address = move[0];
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
