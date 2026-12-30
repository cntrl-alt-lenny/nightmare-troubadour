#include <nnsys/fnd_heap.h>
#include "../game/graphics_file.h"
#include "../game/main_shared.h"
#include "../game/ov015_shared.h"

typedef struct {
    char pad0[8];
    u8 format;
    char pad9[0xb];
    u16 unk14;
    u16 unk16;
} BackgroundBlockView;

extern void func_02007244(void *p);
extern void *func_02006cbc(const char *path, int mode);

void func_ov015_0227d3a8(const char *path) {
    Ov015_0226ba38 *image = &data_ov015_022828a8;
    BackgroundBlockView *block;

    if (image->file != 0) {
        GraphicsFile *file = image->file;

        func_02007244(file);
        NNS_FndFreeToExpHeap(data_020956a4.unk2c, file);
    }
    image->file = func_02006cbc(path, 4);
    block = GraphicsFile_FindBlock(image->file, 'BGDT');
    if (block->format != 0) {
        image->unk8_0 = 1;
    } else {
        image->unk8_0 = 0;
    }
    if (block->format != 0) {
        image->unk8_1 = 1;
    }
    image->width = block->unk14;
    image->height = block->unk16;
}
