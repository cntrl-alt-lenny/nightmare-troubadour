#include "../game/model_resources.h"
typedef unsigned int u32;

extern void *func_02039090(G3dFileHeader *file, u32 fileMagic, u32 blockMagic);

/* The magics are the strings "BCA0" and "JNT0". */
void *func_02038f98(void *file) {
    return func_02039090(file, 0x30414342, 0x30544e4a);
}
