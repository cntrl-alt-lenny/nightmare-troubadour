#include "../game/library_objects.h"

typedef struct {
    unsigned char pad0[9];
    unsigned char unk9;
} G3dMdlSet;

extern void *NNS_G3dGetMdlSet(G3dResFile *file);

unsigned char func_ov000_021b6ec0(G3dResFile *file) {
    G3dMdlSet *set = NNS_G3dGetMdlSet(file);

    return set->unk9;
}
