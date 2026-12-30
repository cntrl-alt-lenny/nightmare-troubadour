#include "../game/object3d.h"

int func_0200e488(ModelPalette *dest, FilePalette *src, char *base, unsigned int count) {
    unsigned int i;

    for (i = 0; i < count; i++) {
        dest->colours = (u16 *)(base + src[i].colourOffset);
        dest->size = src[i].size;
        dest++;
    }
    return 1;
}
