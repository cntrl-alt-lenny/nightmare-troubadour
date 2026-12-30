#include "game/model_resources.h"
typedef unsigned int u32;

extern void *func_0203b1dc(G3dFileHeader *file, u32 fileMagic, u32 blockMagic);

/* The magics are the strings "BCA0" and "JNT0". */
void *func_0203b0e4(void *file) {
    return func_0203b1dc(file, 0x30414342, 0x30544e4a);
}
