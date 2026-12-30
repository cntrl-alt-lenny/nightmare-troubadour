#include "../game/graphics_file.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

int func_0201b5e4(GraphicsFile *file) {
    BackgroundBlock *background = GraphicsFile_FindBlock(file, 'BGDT');

    return background != 0 ? background->tileSize : 0;
}
