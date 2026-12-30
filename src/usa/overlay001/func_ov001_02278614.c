#include <nnsys/fnd_heap.h>
#include "../game/main_shared.h"
#include "../game/graphics_file.h"
#include "../game/ov001_shared.h"

typedef unsigned int u32;

extern void *func_02006cbc(const char *path, int mode);
extern u32 func_02032d60(u32 size, int b, int c);
extern u32 func_02032f34(u32 size, int b, int c);
extern int func_0201a658(GraphicsFile *file, int texture, int palette);
extern void func_02007244(void *p);

void func_ov001_02278614(Ov001_022613a4 *texture, const char *path, int size) {
    void *file = func_02006cbc(path, 4);

    texture->unk0 = size;
    texture->unk4 = func_02032d60(size * size, 0, 0);
    texture->unk8 = func_02032f34(0x200, 0, 0);
    func_0201a658(file, (texture->unk4 & 0xffff) << 3, (texture->unk8 & 0xffff) << 3);
    func_02007244(file);
    NNS_FndFreeToExpHeap(data_020956a4.unk2c, file);
}
