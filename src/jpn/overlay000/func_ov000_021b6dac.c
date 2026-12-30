#include "../game/library_objects.h"

typedef struct {
    unsigned char pad0[9];
    unsigned char unk9;
} G3dMdlSet;

unsigned char func_ov000_021b6dac(G3dResFile *file) {
    int offset = *(int *)((char *)file + file->headerSize);

    return ((G3dMdlSet *)((char *)file + offset))->unk9;
}
