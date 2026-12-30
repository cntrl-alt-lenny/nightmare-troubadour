#include "game/memory_clear.h"
#include "game/object3d.h"

extern int func_0200f0d4(Object3d *object);
extern int TextureVram_CancelObjectUploads(void *key);

void func_0200bd58(Object3d *object) {
    object->removalFrames++;
    if (object->removalFrames <= 2) {
        return;
    }
    func_0200f0d4(object);
    TextureVram_CancelObjectUploads(object);
    if (object->free) {
        object->free(object->freeArgument);
    }
    MI_CpuClear32(object, sizeof(*object));
}
