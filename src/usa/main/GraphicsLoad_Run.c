#include "../game/graphics_file.h"
#include "../game/background_load.h"
extern int func_0201b398(GraphicsLoadRequest *load, PaletteBlock *block);
extern int func_0201abc0(GraphicsLoadRequest *load, BackgroundBlock *block);
extern int func_0201aac8(GraphicsLoadRequest *load, SpriteBlock *block);

int GraphicsLoad_Run(GraphicsLoadRequest *load) {
    GraphicsFile *header = load->file;
    int count = header->count;
    GraphicsBlock *block = (GraphicsBlock *)((char *)header + header->headerSize);
    int i;

    for (i = 0; i < count; i++) {
        switch (block->tag) {
        case BLOCK_PALETTE:
            if (load->paletteOffset != -1) {
                func_0201b398(load, (PaletteBlock *)block);
            }
            break;
        case BLOCK_BACKGROUND:
            func_0201abc0(load, (BackgroundBlock *)block);
            break;
        case BLOCK_SPRITES:
            func_0201aac8(load, (SpriteBlock *)block);
            break;
        }
        block = (GraphicsBlock *)((char *)block + block->length);
    }
    return 0;
}
