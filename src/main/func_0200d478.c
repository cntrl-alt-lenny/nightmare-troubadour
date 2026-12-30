typedef unsigned int u32;

typedef struct ListNode ListNode;

typedef struct VramBlock {
    struct VramBlock *next;
    struct VramBlock *prev;
    const void *source;
    u32 unkc_0 : 12;
    u32 address : 20;
} VramBlock;

typedef struct ModelPalette {
    void *colours;
    u32 size;
    u32 address;
} ModelPalette;

typedef struct {
    u32 address;
    int index;
} PendingMove;

typedef struct Object3d {
    char pad0[0x18];
    ModelPalette *palettes;
    char pad1c[0x4c];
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
    PendingMove textureMove;
    PendingMove paletteMove;
    void *paletteBackup;
    int adjustedPalette;
    struct Object3d *parent;
} Object3d;

extern Object3d data_02117d28[0x80];

extern void DC_FlushRange(void *start, u32 size);
extern void GX_BeginLoadTexPltt(void);
extern void GX_LoadTexPltt(const void *source, unsigned int offset, unsigned int size);
extern void GX_EndLoadTexPltt(void);
extern VramBlock *func_0200fe74(ModelPalette *palette);
extern int List_Unlink(ListNode *node);
extern VramBlock *TextureVram_InsertByAddress(VramBlock *block, VramBlock *after);

int func_0200d478(void) {
    u32 address;
    ModelPalette *palette;
    VramBlock *block;
    VramBlock *first;
    Object3d *object = data_02117d28;
    int i;

    for (i = 0; i < 0x80; i++, object++) {
        if (object->parent == 0 && !object->uploading && object->used && object->ready &&
            object->paletteMovePending) {
            ModelPalette *palettes = object->palettes;
            PendingMove *move = &object->paletteMove;

            palette = &palettes[move->index];
            address = move->address;
            DC_FlushRange(palette->colours, palette->size);
            GX_BeginLoadTexPltt();
            GX_LoadTexPltt(palette->colours, address, palette->size);
            GX_EndLoadTexPltt();
            block = func_0200fe74(palette);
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
