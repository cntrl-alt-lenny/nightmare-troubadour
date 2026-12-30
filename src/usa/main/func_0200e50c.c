#include "../game/object3d.h"

int func_0200e50c(ModelTexture *dst, FileTexture *src, char *base, unsigned int count) {
    unsigned int i;

    for (i = 0; i < count; i++) {
        dst[i].format = src[i].format;
        dst[i].width = src[i].width;
        dst[i].height = src[i].height;
        dst[i].pixels = base + src[i].pixelOffset;
        dst[i].pixelBytes = src[i].pixelBytes;
        dst[i].extra = base + src[i].extraOffset;
        dst[i].extraBytes = src[i].extraBytes;
        dst[i].unk1c = src[i].unk18;
    }
    return 1;
}
